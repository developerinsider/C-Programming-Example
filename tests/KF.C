/* KF.C - test bench helper for Turbo C++.
   KF name.KEY   loads a script of keys, waits and photos, stays resident
   KF /D file    saves the present screen
   A photo holds the text screen or the four planes of a 16 colour mode. Some programs
   draw on a hidden page, so the photo is taken of the page that the monitor shows. */
#include <stdio.h>
#include <dos.h>
#include <string.h>
#include <stdlib.h>

#define MAXCODE 2400
#define KEY 1
#define WAIT 2
#define PHOTO 3
#define IDLE 4
#define MOUSE 5
#define VEC 0x61

struct state {
    char magic[4];
    unsigned pos, len, wait, idle, busy;
    char out[40];
    unsigned code[MAXCODE];
} st;

extern unsigned _heaplen = 4096;
extern unsigned _stklen = 1024;

void interrupt (*old1c)(void);
void interrupt (*old16)(void);
static unsigned char pal[800];
static unsigned char head[8];

static void photo(char *name)
{
    /* static: in an interrupt the stack is not in our data segment, so the
       near address of a local variable would point somewhere else. */
    static int h;
    static unsigned n;
    unsigned size, p, start;
    unsigned char mode = peekb(0x40, 0x49), gc4, gc5;
    if (_dos_creat(name, 0, &h)) return;
    head[0] = 'D'; head[1] = 'I'; head[2] = mode;
    head[3] = peekb(0x40, 0x4A); head[4] = peekb(0x40, 0x84);
    head[5] = peekb(0x40, 0x50); head[6] = peekb(0x40, 0x51); head[7] = 0;
    _dos_write(h, (void far *)head, 8, &n);
    if (mode <= 3 || mode == 7) {
        size = head[3] * (head[4] + 1) * 2;
        _dos_write(h, MK_FP(mode == 7 ? 0xB000 : 0xB800, peek(0x40, 0x4E)), size, &n);
    } else {
        _ES = FP_SEG((void far *)pal); _DX = FP_OFF(pal); _AX = 0x1009; geninterrupt(0x10);
        _ES = FP_SEG((void far *)pal); _DX = FP_OFF(pal) + 17; _CX = 256; _BX = 0; _AX = 0x1017; geninterrupt(0x10);
        _dos_write(h, (void far *)pal, 17 + 768, &n);
        size = head[3] * (mode == 0x12 ? 480 : mode == 0x10 ? 350 : 200);
        outportb(0x3D4, 0x0C); start = inportb(0x3D5) << 8;
        outportb(0x3D4, 0x0D); start |= inportb(0x3D5);
        outportb(0x3CE, 4); gc4 = inportb(0x3CF);
        outportb(0x3CE, 5); gc5 = inportb(0x3CF); outportb(0x3CF, gc5 & 0xF7);
        for (p = 0; p < 4; p++) {
            outportb(0x3CE, 4); outportb(0x3CF, p);
            _dos_write(h, MK_FP(0xA000, start), size, &n);
        }
        outportb(0x3CE, 4); outportb(0x3CF, gc4);
        outportb(0x3CE, 5); outportb(0x3CF, gc5);
    }
    _dos_close(h);
}

static int push(unsigned key)
{
    unsigned tail = peek(0x40, 0x1C), next = tail + 2;
    if (next >= peek(0x40, 0x82)) next = peek(0x40, 0x80);
    if (next == peek(0x40, 0x1A)) return 0;
    poke(0x40, tail, key);
    poke(0x40, 0x1C, next);
    st.idle = 0;
    return 1;
}

void interrupt tick(void)
{
    char *digits;
    (*old1c)();
    if (st.busy) return;
    if (st.wait) { st.wait--; return; }
    st.busy = 1;
    while (st.pos < st.len) {
        unsigned op = st.code[st.pos], arg = st.code[st.pos + 1];
        if (op == KEY) { if (!push(arg)) break; }
        else if (op == IDLE) { if (!st.idle) break; }
        else if (op == PHOTO) {
            digits = strchr(st.out, '#');
            if (digits) { digits[0] = '0' + arg; photo(st.out); digits[0] = '#'; }
        }
        else if (op == MOUSE) {
            _CX = arg; _DX = st.code[st.pos + 3]; _AX = 4; geninterrupt(0x33);
            st.pos += 2;
        }
        else if (op == WAIT) { st.wait = arg; st.pos += 2; break; }
        st.pos += 2;
    }
    st.busy = 0;
}

#pragma argsused
void interrupt keys(unsigned bp, unsigned di, unsigned si, unsigned ds, unsigned es,
                    unsigned dx, unsigned cx, unsigned bx, unsigned ax)
{
    unsigned char fn = ax >> 8;
    if (fn == 0 || fn == 0x10) {
        enable();
        while (peek(0x40, 0x1A) == peek(0x40, 0x1C)) { st.idle = 1; __emit__(0xF4); }
        st.idle = 0;
    }
    _chain_intr(old16);
}

int main(int argc, char **argv)
{
    struct state far *live = (struct state far *)getvect(VEC);
    FILE *f;
    int resident;
    if (argc == 3 && !strcmpi(argv[1], "/D")) { photo(argv[2]); return 0; }
    if (argc != 3 || (f = fopen(argv[1], "rb")) == NULL) { puts("KF script.KEY out#.BIN"); return 1; }
    st.len = fread(st.code, 2, MAXCODE, f);
    fclose(f);
    strcpy(st.out, argv[2]);
    memcpy(st.magic, "KFv1", 4);
    st.pos = st.wait = st.idle = st.busy = 0;
    resident = live && !_fmemcmp(live->magic, st.magic, 4);
    if (resident) { disable(); _fmemcpy(live, &st, sizeof st); enable(); return 0; }
    old1c = getvect(0x1C);
    old16 = getvect(0x16);
    setvect(VEC, (void interrupt (*)())(void far *)&st);
    setvect(0x16, (void interrupt (*)())keys);
    setvect(0x1C, tick);
    keep(0, _SS + (_SP >> 4) + 16 - _psp);
    return 0;
}
