# Chess Game

A Qt-based chess game implementation with a graphical user interface. This project implements a simplified version of chess where the game is won by capturing the opponent's king.

## Project Structure

```
chess/
├── src/                    # Source files (.cpp)
│   ├── main.cpp
│   ├── chess.cpp
│   ├── chessboard.cpp
│   ├── chesspiece.cpp
│   ├── mainwindow.cpp
│   └── [piece files].cpp
├── include/                # Header files (.hh)
│   ├── chess.hh
│   ├── chessboard.hh
│   ├── chesspiece.hh
│   ├── mainwindow.hh
│   └── [piece files].hh
├── resources/              # Resource files
│   ├── chess_icons.qrc
│   └── pieces/            # Chess piece images
├── build/                  # Build output directory
├── chess.pro               # Qt project file
├── chess.pro.user          # Qt Creator user settings
├── Instructions.txt        # Game instructions
└── README.md              # This file
```

## Prerequisites

Before building and running this project, ensure you have the following installed:

1. **Qt 6.7.2** (or compatible version)
   - Download from [Qt Official Website](https://www.qt.io/download)
   - Make sure to install the MinGW 64-bit compiler during Qt installation

2. **MinGW-w64** (usually included with Qt)
   - Should be located at `C:\Qt\Tools\mingw1310_64\` or similar
   - Required tools: `g++`, `gdb`, `mingw32-make`

## Environment Setup

### Add Qt and MinGW to PATH

Add the following directories to your system PATH environment variable:

- `C:\Qt\6.7.2\mingw_64\bin` (Qt binaries)
- `C:\Qt\Tools\mingw1310_64\bin` (MinGW compiler)

**To add to PATH:**
1. Open System Properties → Environment Variables
2. Edit the `Path` variable under "System variables"
3. Add the directories above
4. Restart your terminal/IDE

### Verify Installation

Open PowerShell or Command Prompt and verify the tools are accessible:

```powershell
qmake --version
mingw32-make --version
g++ --version
```

## Building and Running

### Method 1: Using Qt Creator (Recommended)

1. **Open the project:**
   - Launch Qt Creator
   - File → Open File or Project
   - Select `chess.pro`

2. **Configure the project:**
   - Qt Creator will prompt you to configure the project
   - Select the appropriate Qt kit (Qt 6.7.2 with MinGW 64-bit)

3. **Build the project:**
   - Click the Build button (or press `Ctrl+B`)
   - Wait for the build to complete

4. **Run the game:**
   - Click the Run button (or press `Ctrl+R`)
   - The chess game window will open

### Method 2: Manual Build (Command Line)

#### Build the Project

```powershell
# Navigate to project root
cd path\to\chess

# Create build directory (if it doesn't exist)
mkdir build -ErrorAction SilentlyContinue
cd build

# Generate Makefile
qmake ..\chess.pro

# Build the project
mingw32-make

# The executable will be at:
# build\Desktop_Qt_6_7_2_MinGW_64_bit-Debug\debug\chess.exe
```

#### Run the Executable

```powershell
# From the build directory
.\Desktop_Qt_6_7_2_MinGW_64_bit-Debug\debug\chess.exe

# Or from the project root
.\build\Desktop_Qt_6_7_2_MinGW_64_bit-Debug\debug\chess.exe
```

**Note:** If you get a "DLL missing" error, add Qt's bin directory to your PATH for the current session:

```powershell
$env:PATH += ";C:\Qt\6.7.2\mingw_64\bin"
.\build\Desktop_Qt_6_7_2_MinGW_64_bit-Debug\debug\chess.exe
```

#### Clean Build Artifacts

```powershell
cd build
mingw32-make clean
```

## Game Rules

This implementation follows simplified chess rules:

- **Two players** (black and white) take turns
- **Win condition**: Capture the opponent's king (not checkmate)
- **Standard piece movements** are implemented:
  - **Pawns**: Move one square forward (or two on first move), capture diagonally
  - **Knights**: Move in L-shape (two squares one direction, one square perpendicular)
  - **Bishops**: Move diagonally any number of squares
  - **Rooks**: Move horizontally or vertically any number of squares
  - **Queens**: Move in any direction (combines Bishop and Rook)
  - **Kings**: Move one square in any direction
- **No special moves**: Castling and en passant are not implemented
- **Pawn promotion**: Automatically promotes to Queen when reaching the opposite end

## How to Play

1. **Starting the Game:**
   - Launch the application
   - A new game starts automatically with white going first
   - White pieces are at the bottom, black pieces at the top

2. **Making Moves:**
   - Click on one of your pieces to select it (highlighted with yellow border)
   - Valid moves are highlighted with red borders
   - Click on a highlighted square to move the piece
   - Click on another of your pieces to change selection
   - Click elsewhere to deselect

3. **Game Information:**
   - The label below the board shows whose turn it is
   - When the game ends, it displays the winner

4. **Controls:**
   - **Restart button**: Starts a new game (white goes first)
   - **Quit button**: Closes the application

## Troubleshooting

### Build Errors

**Error: "qmake: command not found"**
- Solution: Add Qt bin directory to PATH (see Environment Setup)
- Verify Qt is installed correctly
- Try using the full path: `C:\Qt\6.7.2\mingw_64\bin\qmake.exe`

**Error: "mingw32-make: command not found"**
- Solution: Add MinGW bin directory to PATH
- Verify MinGW is installed (usually comes with Qt)

**Error: "Cannot find include file"**
- Solution: Check that `INCLUDEPATH += include` is in `chess.pro`
- Verify header files are in the `include/` directory
- Ensure all source files reference headers correctly

**Error: "No rule to make target"**
- Solution: Verify all source and header paths in `chess.pro` are correct
- Check that files exist in `src/` and `include/` directories

### Runtime Errors

**Error: "The program can't start because Qt5Core.dll is missing" or "Qt6Core.dll is missing"**
- Solution: Add Qt bin directory to PATH
- Or copy required Qt DLLs to the executable directory
- Common Qt DLLs needed: `Qt6Core.dll`, `Qt6Gui.dll`, `Qt6Widgets.dll`

**Error: "Application failed to start"**
- Solution: Ensure all Qt DLLs are accessible
- Check that the resource file (`chess_icons.qrc`) is properly compiled
- Verify Qt version matches between build and runtime

**Error: "Resource file not found"**
- Solution: Ensure `resources/chess_icons.qrc` exists
- Verify the `pieces/` folder is in `resources/`
- Rebuild the project to regenerate resource files

## Development

### Project Organization

- **Source files** (`.cpp`) are located in `src/`
- **Header files** (`.hh`) are located in `include/`
- **Resource files** (images, etc.) are in `resources/`
- **Build output** goes to `build/`

### Adding New Files

When adding new source or header files:

1. Add the file to the appropriate directory (`src/` or `include/`)
2. Update `chess.pro`:
   - Add source file path to `SOURCES +=` section
   - Add header file path to `HEADERS +=` section
3. Rebuild the project

### Code Style

- Follow C++17 standard
- Use descriptive variable and function names
- Maintain separation of concerns
- Keep code modular and well-organized

## Important Notes

- **Qt Required**: This application requires Qt to compile and run. The graphical interface is built entirely with Qt widgets.
- **Cannot Run Without Qt**: The application cannot be run without Qt libraries. You must have Qt installed to build and execute this project.
- **Existing Executable**: If you have a pre-built executable, it will only run if Qt DLLs are accessible (either in PATH or in the same directory).

## License

This project is part of a university course assignment.

## Author Information

- **Student**: Long Pham
- **UserID**: bfn799
- **Email**: long.pham@tuni.fi

---

For detailed game instructions, see `Instructions.txt` in the project root.
