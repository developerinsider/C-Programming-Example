#!/usr/bin/env python3
"""Tests every example in the real Turbo C++ 3.0, inside DOSBox and without a window.

  python3 tests/run.py                 test all examples
  python3 tests/run.py prime loops/    test only the examples whose path contains one of the words
  python3 tests/run.py --write         also write the real screens into the Output comments
  python3 tests/run.py --shots FOLDER  also save the screens of the graphics examples as PNG files

Each example is compiled as C and as C++ and must give no error and no warning. Then it runs with
the input from programs.json. KF.C types this input like a reader and photographs the screen.
A run with "ends" is for a program that stops by itself: the photo is taken after its end.

DOSBOX and TURBOC3 name another DOSBox Staging or another Turbo C++ folder. The default is the
Turbo C++ app for macOS from https://developerinsider.co/turbocpp/. Your files are never changed:
the test works with a copy in a temporary folder."""
import argparse, json, os, re, shutil, struct, subprocess, sys, tempfile, time, zlib
from concurrent.futures import ThreadPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
APP = "/Applications/TurboCPP.app/Contents/"
DOSBOX = os.environ.get("DOSBOX", APP + "Helpers/DOSBox Staging.app/Contents/MacOS/dosbox")
TURBOC3 = os.environ.get("TURBOC3", APP + "Resources/TURBOC3")
CONFIG = """[sdl]
output = texture
texture_renderer = software
[dosbox]
startup_verbosity = quiet
[cpu]
cpu_cycles = max
cpu_cycles_protected = max
[mixer]
nosound = true
"""
TYPE, WAIT, PHOTO, IDLE, MOUSE = 1, 2, 3, 4, 5
ENTER, SPACE = 0x1C0D, 0x3920
KEYS = {"@esc": 0x011B, "@up": 0x4800, "@down": 0x5000, "@left": 0x4B00, "@right": 0x4D00}


def dosbox(drive, commands, limit):
    """Runs DOS commands. Returns False if they do not end in time."""
    call = [DOSBOX, "--conf", drive + "/dosbox.conf", "--noprimaryconf", "--nolocalconf"]
    for command in ["mount c " + drive, "c:", "set PATH=C:\\TURBOC3\\BIN;Z:\\", *commands, "exit"]:
        call += ["-c", command]
    quiet = dict(os.environ, SDL_VIDEODRIVER="dummy", SDL_AUDIODRIVER="dummy")
    try:
        subprocess.run(call, env=quiet, cwd=drive, timeout=limit, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        return True
    except subprocess.TimeoutExpired:
        return False


def script(run):
    """Turns a run from programs.json into the script for KF: what to type and when to take a photo."""
    steps = run.get("steps") or run.get("type", []) + ([] if run.get("ends") else ["@photo", "@key"])
    # A photo shows everything only when the program waits for a key. Animations never
    # wait, so their steps begin with @wait and say how long to let them run.
    codes = [] if steps and steps[0].startswith(("@wait", "@idle")) else [IDLE, 0]
    photos = 0
    for step in steps:
        command, *numbers = step.split() if step.startswith("@") else ("", )
        if command == "@photo":
            if codes[-2] not in (WAIT, IDLE):
                codes += [IDLE, 0]
            codes += [PHOTO, photos]
            photos += 1
        elif command == "@wait":
            codes += [WAIT, int(numbers[0])]
        elif command == "@idle":
            codes += [IDLE, 0]
        elif command == "@mouse":
            codes += [MOUSE, int(numbers[0]), 0, int(numbers[1])]
        elif command == "@key":
            codes += [TYPE, SPACE]
        elif command in KEYS:
            codes += [TYPE, KEYS[command]]
        else:
            codes += [IDLE, 0]
            for letter in step:
                codes += [TYPE, ord(letter)]
            codes += [TYPE, ENTER]
    return struct.pack("<%dH" % len(codes), *codes)


def screen(path):
    """Reads a photo. Returns the lines of a text screen, or (width, height, pixels) of a picture."""
    data = open(path, "rb").read()
    mode, columns, rows, body = data[2], data[3], data[4] + 1, data[8:]
    if mode <= 3:
        lines = [body[row * columns * 2:(row + 1) * columns * 2:2].decode("cp437").replace("\0", " ").rstrip() for row in range(rows)]
        while lines and not lines[-1]:
            lines.pop()
        return lines
    # 16 colors in four layers, one bit of the color number in each
    palette, colors, layers = body[:17], body[17:785], body[785:]
    width, height = columns * 8, {0x12: 480, 0x10: 350}.get(mode, 200)
    size = columns * height
    shades = [bytes(value * 255 // 63 for value in colors[index * 3:index * 3 + 3]) for index in palette[:16]]
    pixels = bytearray()
    for bits in zip(*(layers[n * size:(n + 1) * size] for n in range(4))):
        for shift in range(7, -1, -1):
            pixels += shades[sum((byte >> shift & 1) << n for n, byte in enumerate(bits))]
    return width, height, bytes(pixels)


def save_png(path, picture):
    width, height, pixels = picture
    rows = b"".join(b"\0" + pixels[y * width * 3:(y + 1) * width * 3] for y in range(height))
    part = lambda kind, data: struct.pack(">I", len(data)) + kind + data + struct.pack(">I", zlib.crc32(kind + data))
    header = struct.pack(">IIBBBBB", width, height, 8, 2, 0, 0, 0)
    with open(path, "wb") as file:
        file.write(b"\x89PNG\r\n\x1a\n" + part(b"IHDR", header) + part(b"IDAT", zlib.compress(rows, 9)) + part(b"IEND", b""))


def output_comment(screens, name):
    several = len(screens) > 1
    parts = [("%s %d\n" % (name, n + 1) if several else "") + "\n".join(lines) for n, lines in enumerate(screens)]
    return "\n/*\nOutput\n\n" + "\n\n".join(parts) + "\n*/\n"


def without_output(text):
    return re.sub(r"\n/\*\nOutput\n.*?\n\*/\n$", "", text, flags=re.S)


def test(drive, number, path, example, options):
    folder = "T%03d" % number
    place = os.path.join(drive, folder)
    os.makedirs(place)
    source = open(os.path.join(ROOT, path), encoding="ascii").read()
    dos = os.path.basename(path).upper()  # some messages show the name of the file
    with open(place + "/" + dos, "w", newline="\r\n") as file:
        file.write(source)
    runs = [*example.get("show", []), *example.get("check", [])]
    commands = ["echo off", "cd \\" + folder, "tcc -P -c -oCPP.OBJ %s > CPP.TXT" % dos, "tcc -ePROG.EXE %s GRAPHICS.LIB > C.TXT" % dos, "config -set cpu_cycles=20000"]
    for n, run in enumerate(runs):
        with open(place + "/K%d.KEY" % n, "wb") as file:
            file.write(script(run))
        # Every run starts with the same files
        commands += ["del *.DAT > NUL", *("copy C:\\%s\\FILES\\%s . > NUL" % (folder, name) for name in example.get("files", {}))]
        commands += ["cls", "\\KF K%d.KEY C:\\%s\\R%d_#.BIN" % (n, folder, n), "PROG.EXE " + run.get("args", "")]
        if run.get("ends"):
            commands.append("\\KF /D C:\\%s\\R%d_0.BIN" % (folder, n))
    if example.get("files"):
        os.makedirs(place + "/FILES")
        for name, text in example["files"].items():
            with open(place + "/FILES/" + name, "w", newline="") as file:
                file.write(text)

    problems, screens = [], []
    if not dosbox(drive, commands, 12 + 4 * len(runs) + (25 if path.startswith("Graphics") else 0)):
        problems.append("does not end. It waits for more input than programs.json has.")
    for language, name in (("C", "C.TXT"), ("C++", "CPP.TXT")):
        for line in open(place + "/" + name, encoding="cp437"):
            if re.search(r"\b(Error|Warning|Fatal)\b", line):
                problems.append("as %s: %s" % (language, line.strip()))
    for n, run in enumerate(runs):
        photos = sorted(name for name in os.listdir(place) if re.fullmatch(r"R%d_\d\.BIN" % n, name))
        views = [screen(place + "/" + name) for name in photos]
        if not views:
            problems.append("run %d shows nothing." % (n + 1))
        elif "expect" in run and not any(run["expect"] in "\n".join(view) for view in views):
            problems.append("%s should show %r, but shows:\n%s" % (run.get("type") or run.get("steps"), run["expect"], "\n".join(views[-1][-8:])))
        elif "expect" not in run:
            screens += views

    texts = [view for view in screens if isinstance(view, list)]
    if options.shots:
        for n, view in enumerate(view for view in screens if isinstance(view, tuple)):
            save_png(os.path.join(options.shots, "%s-%d.png" % (path.split("/")[1].split(".")[0].lower(), n + 1)), view)
    if texts and not problems:
        wanted = without_output(source) + output_comment(texts, "Screen" if "steps" in runs[0] else "Run")
        if wanted != source and options.write:
            with open(os.path.join(ROOT, path), "w", newline="\n") as file:
                file.write(wanted)
        elif wanted != source:
            problems.append("the Output comment differs from the real screen. Use --write to update it.\n"
                            + "\n".join(line for view in texts for line in view))
    return problems


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("words", nargs="*")
    parser.add_argument("--write", action="store_true")
    parser.add_argument("--shots", metavar="FOLDER")
    options = parser.parse_args()
    for needed in (DOSBOX, TURBOC3 + "/BIN/TCC.EXE"):
        if not os.path.exists(needed):
            sys.exit("Not found: %s\nInstall Turbo C++ from https://developerinsider.co/turbocpp/ or set DOSBOX and TURBOC3." % needed)
    if options.shots:
        os.makedirs(options.shots, exist_ok=True)

    examples = json.load(open(HERE + "/programs.json"))
    sources = {os.path.relpath(os.path.join(folder, name), ROOT).replace(os.sep, "/")
               for folder, _, names in os.walk(ROOT) for name in names
               if name.lower().endswith(".c") and folder != HERE and ".git" not in folder}
    failed = 0
    for path in sorted(sources ^ set(examples)):
        failed += 1
        print("FAIL  %s  %s" % (path, "has no entry in programs.json." if path in sources else "does not exist."))

    chosen = [path for path in examples if path in sources and (not options.words or any(word.lower() in path.lower() for word in options.words))]
    started = time.time()
    with tempfile.TemporaryDirectory(prefix="turboc-") as drive:
        shutil.copytree(TURBOC3, drive + "/TURBOC3")
        shutil.copy(HERE + "/KF.C", drive)
        with open(drive + "/dosbox.conf", "w") as file:
            file.write(CONFIG)
        if not dosbox(drive, ["tcc KF.C > KF.TXT"], 30) or not os.path.exists(drive + "/KF.EXE"):
            sys.exit("KF.C could not be compiled.")
        with ThreadPoolExecutor(4) as pool:
            work = [pool.submit(test, drive, n, path, examples[path], options) for n, path in enumerate(chosen)]
            for path, result in zip(chosen, work):
                problems = result.result()
                failed += bool(problems)
                print("%s  %s" % ("FAIL" if problems else "ok  ", path), *problems, sep="\n      " if problems else "", flush=True)
    print("\n%d examples, %d with problems, %d seconds." % (len(chosen), failed, time.time() - started))
    sys.exit(bool(failed))


if __name__ == "__main__":
    main()
