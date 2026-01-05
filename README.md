# Bank Management System

Minimal Data Structures & Algorithms project workspace containing a single C++ source file `project.cpp`.

This repository contains a working C++ program (single-file) used for coursework or practice. The README explains how to build and run the program on Windows using PowerShell and the included VS Code g++ build task.

## Assumptions
- The main source file is `project.cpp` at the repository root.
- You have a working g++ toolchain available on Windows (for example MSYS2/UCRT64 or MinGW) and PowerShell as the shell.
- Visual Studio Code is optional but a task is supplied for convenience.

## Build

Option A — Use the provided VS Code build task

1. Open `project.cpp` in VS Code.
2. Run the build task: Terminal > Run Build Task... > select "C/C++: g++ build active file".

Option B — PowerShell / command-line (example)

Open PowerShell in the project folder and run (replace path to g++ if needed):

```powershell
C:\msys64\ucrt64\bin\g++.exe -fdiagnostics-color=always -g project.cpp -o project.exe -lstdc++ -lm
# or a generic g++ if available on PATH:
g++ -std=c++17 -O2 project.cpp -o project.exe
```

The command above produces `project.exe` in the same folder.

## Run

From PowerShell in the project folder:

```powershell
.\project.exe
```

If the program reads from stdin, you can pipe or redirect input:

```powershell
Get-Content input.txt | .\project.exe
# or
.\project.exe < input.txt
```

## Notes
- If you use the VS Code task included in the workspace, it invokes the specific g++ binary shown in the task configuration created by the debugger/IDE. Adjust if you use a different toolchain.
- If you add more source files later, update the build command or create a build system (CMake, Makefile, etc.).

## Contributing
- Small fixes and documentation improvements are welcome. Keep changes small and add short descriptions for PRs.

## License
This repository is provided under the MIT license (see LICENSE file if you add one).

## Contact
If you need help, open an issue or contact the repository owner.
