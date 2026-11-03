# Chess

A C++ desktop chess application built with Qt Widgets and CMake. It offers a two-player mode, a Stockfish opponent, highlighted legal destinations, and basic game controls.

## Screenshots

| Main menu | Game board |
| --- | --- |
| ![Chess main menu](docs/screenshots/main-menu.png) | ![Chess board](docs/screenshots/game-board.png) |
| **Two-player move** | **Stockfish reply** |
| ![Board after the e2-e4 move](docs/screenshots/after-e4.png) | ![Stockfish replies with Ng8-f6](docs/screenshots/stockfish-response.png) |

The screenshots were captured from the running Windows application. The last image shows one Stockfish reply after the white `e2-e4` move.

## Features

- Two-player chess on one computer.
- Player-versus-Stockfish mode.
- Click a piece to highlight available destinations, then click a destination to move.
- Resign and restart controls.
- Check, checkmate, stalemate, and insufficient-material checks are implemented in the application code.
- Optional Python command-line demonstration for Stockfish using `python-chess` (`bot_move.py`). It is separate from the Qt application.

## Architecture

```mermaid
flowchart LR
    Menu[MainMenu] --> Game[ChessGame]
    Game --> Window[MainWindow / Qt Widgets]
    Window --> Board[Board and chess rules]
    Window --> Engine[Stockfish interface / QProcess]
    Engine --> Stockfish[Bundled Stockfish 16.1]
```

The GUI and chess rules are implemented in C++. On Windows, `Stockfish` is started as a separate UCI process located beside the application executable.

## Build on Windows

### Requirements

- CMake 3.22 or newer.
- Qt 6.10.3 Widgets for MinGW 13.1 x64 (the verified configuration).
- The matching Qt MinGW compiler and Ninja on `PATH`.
- An x86-64 processor that supports SSE4.1 and POPCNT for the bundled engine binary.

Use the Qt and MinGW toolchain from the same Qt installation. Do not combine a MinGW Qt build with MSVC tools.

From PowerShell, set `$QtRoot` to the directory containing the matching `lib`, `include`, and `bin` folders, then run:

```powershell
$QtRoot = "C:\Qt\6.10.3\mingw_64"
$MinGWRoot = "C:\Qt\Tools\mingw1310_64"
$env:Path = "$MinGWRoot\bin;$QtRoot\bin;$env:Path"

cmake -S . -B build -G Ninja -DCMAKE_PREFIX_PATH="$QtRoot"
cmake --build build --config Release
```

The build copies the bundled Windows Stockfish executable beside `MyChessProject.exe`. Launch the app with:

```powershell
& .\build\MyChessProject.exe
```

For a deployable Qt folder, run `windeployqt` from the same Qt installation:

```powershell
windeployqt --release --compiler-runtime --no-translations .\build\MyChessProject.exe
```

The commands above were verified with Qt 6.10.3, MinGW 13.1, CMake 4.4.4, and Ninja on Windows 11. Qt DLL deployment is needed when moving the executable to a machine without that Qt kit.

## Optional Python helper

The Qt application does not use `bot_move.py`. To run the optional, bounded engine-versus-engine demonstration, install `python-chess` and execute:

```powershell
py -m pip install python-chess
py .\bot_move.py --max-plies 20 --time-limit 0.1
```

Pass `--engine <path>` to use another UCI-compatible engine. This helper was syntax-checked but not run in the verified environment because `python-chess` was not installed.

## Third-party engine and licensing

The repository includes a Stockfish 16.1 Windows executable and Stockfish source files. Stockfish is distributed under GNU GPL version 3; see [`stockfish/Copying.txt`](stockfish/Copying.txt) and [`stockfish/AUTHORS`](stockfish/AUTHORS) for the included license and attribution. The executable is about 70 MB and targets x86-64 CPUs with SSE4.1 and POPCNT.

The repository does not currently specify a top-level license for the Qt application code. The project owner should choose one before granting reuse rights to that code.

## Verification and limitations

- CMake configure and Windows build completed successfully with the toolchain above.
- The main menu and board rendered. In two-player mode, selecting the white e-pawn and moving it from `e2` to `e4` worked.
- Stockfish 16.1 answered a UCI handshake and returned a legal move in a bounded command-line check.
- The player-versus-bot GUI path was smoke-tested after a duplicate engine-call fix; see the project report for the exact move and result.
- No automated C++ test suite is present. Chess edge cases and the optional Python helper have not been exhaustively tested.
- Stockfish search currently runs synchronously from the GUI path and can make the window unresponsive while the engine is thinking.
- The Linux/macOS engine path is present in code but has not been built or tested.
