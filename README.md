# Wompus Game

A textual and GUI-based Wompus World game written in C.

## Setup and Run

### Prerequisites
1.  **GCC Compiler** (MinGW for Windows)
2.  **Visual Studio Code** (VS Code)
3.  **C/C++ Extension** for VS Code (by Microsoft)

### Setup in VS Code

1.  **Install the Compiler**:
    Ensure you have MinGW installed and added to your system PATH.

2.  **Open Project**:
    Open the folder `Wompus_C` in VS Code.

3.  **Configure Build Task**:
    *   Press `Ctrl+Shift+B` to run a build task.
    *   If none exists, go to **Terminal -> Configure Default Build Task**.
    *   Choose **C/C++: gcc.exe build active file**.
    *   This will create a `.vscode/tasks.json` file. You can edit it to link libraries for the GUI version.

4.  **Edit tasks.json (Optional for GUI)**:
    To run the GUI version properly within VS Code, find the `"args"` section in `.vscode/tasks.json` and ensure it looks like this for `main_gui.c`:

    ```json
    "args": [
        "-fdiagnostics-color=always",
        "-g",
        "${file}",
        "${fileDirname}/game_logic.c",
        "-o",
        "${fileDirname}/${fileBasenameNoExtension}.exe",
        "-lwinmm",
        "-lgdi32"
    ]
    ```

### Compilation via Terminal

You can also use the built-in terminal in VS Code (`Ctrl + `).

**Compile Console Version:**
```bash
gcc main_console.c game_logic.c -o wompus_console.exe
```

**Compile GUI Version:**
```bash
gcc main_gui.c game_logic.c -o wompus_gui.exe -lwinmm -lgdi32
```

### Running the Game

Run the generated executable from the terminal:

```bash
./wompus_console.exe
```

or

```bash


./wompus_gui.exe
``` 
<img width="490" height="588" alt="image" src="https://github.com/user-attachments/assets/162887b7-156e-49a9-85bd-dac1cd5fcae6" />


<img width="489" height="594" alt="image" src="https://github.com/user-attachments/assets/ed42c99c-9be7-4ee5-81f9-405352196748" />
