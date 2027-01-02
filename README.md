<h1>
  <a href="https://developerinsider.co/c-programming-language-example-by-topics/">
    <picture>
      <source media="(prefers-color-scheme: dark)" srcset="https://raw.githubusercontent.com/developerinsider/C-Programming-Example/HEAD/.github/banner-dark.png">
      <img alt="C Programming Examples" src="https://raw.githubusercontent.com/developerinsider/C-Programming-Example/HEAD/.github/banner-light.png">
    </picture>
  </a>
</h1>

260 small C programs for beginners. Each one is explained in simple words on [developerinsider.co](https://developerinsider.co/c-programming-language-example-by-topics/), and all of them were compiled and run in Turbo C++ 3.0.

| Topic | Programs |
|---|---|
| [First programs](Introduction/README.MD) | 12 |
| [Decisions with if and switch](If-else-switch/README.MD) | 17 |
| [Loops](Loops/README.MD) | 25 |
| [Functions and recursion](Functions/README.MD) | 6 |
| [Arrays](Array/README.MD) | 29 |
| [Strings](String/README.MD) | 14 |
| [Pointers](Pointer/README.MD) | 7 |
| [Structures and unions](Stucture/README.MD) | 10 |
| [Files](FileHandling/README.MD) | 5 |
| [Operating systems](OperatingSystem/README.MD) | 17 |
| [Algorithms](Algorithms/README.MD) | 19 |
| [Numerical methods](Numerical/README.MD) | 14 |
| [Data structures](DataStructures/README.MD) | 17 |
| [Networks and security](Networks/README.MD) | 12 |
| [Compilers](Compiler/README.MD) | 4 |
| [Graphics](Graphics/README.MD) | 39 |
| [Command line arguments](CommandLineArgs/README.MD) | 1 |
| [More programs](Others/README.MD) | 10 |
| [Interview problem](Interview/README.MD) | 1 |
| [Small project](Project/README.MD) | 1 |

## All programs as a PDF

[c-programs-with-output.pdf](c-programs-with-output.pdf) is a free book with all 129 examples of the website and their real output: 214 pages, ready to print, with a table of contents. [About the book](https://developerinsider.co/c-programs-pdf/)

## Run a program

- **In Turbo C++:** click **Open in Turbo C++** in the list of a topic. This needs the free [Turbo C++ app](https://developerinsider.co/turbocpp/) for Windows, macOS, Linux or Android. Press **Ctrl+F9** to run the program.
- **With GCC or Clang:** delete the lines with `conio.h`, `clrscr()` and `getch()`. The programs in `Graphics` need `graphics.h`, which only Turbo C++ has.

The last comment of each program, **Output**, shows what it really prints in Turbo C++. An `int` has 16 bits there, so some programs print other numbers with a modern compiler.

## Test the programs

```bash
python3 tests/run.py
```

This compiles every program as C and as C++ in the real Turbo C++, types the input from [tests/programs.json](tests/programs.json) and compares the screen with the **Output** comment. An error, a warning or a different output makes the test fail. It runs in the background without a window and needs Python 3 and the Turbo C++ app. `python3 tests/run.py --help` lists all options.

## Add a program

1. Save it in the folder of its topic. Use a DOS file name: up to 8 letters or digits, then `.C`.
2. Keep every line at 68 characters or less, so that it fits on a phone and in the Turbo C++ editor.
3. Declare all variables at the start of a block. Turbo C++ does not accept `int i` later in the block or inside `for (...)`.
4. Add its input to `tests/programs.json`. `show` runs appear in the **Output** comment, `check` runs must print the text in `expect`. If the program stops without waiting for a key, add `"ends": true`.
5. Run `python3 tests/run.py --write name`. This writes the real screen into the **Output** comment.
6. Add it to the list in the README of its folder.

Do not rename or move a program. The website and old links open it by its path.
