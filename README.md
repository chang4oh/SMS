# SMS Drone

A modular C++ and raylib prototype for interactive messaging in drone light shows. The goal is to let audience messages be translated into aerial character displays, with predictive text supporting efficient message processing.

The current implementation provides a two-dimensional (2D) drone-font preview, message history, word prediction, and navigable three-dimensional (3D) workspace.

**Author:** Chang Oh  
**Initial release:** 7/06/26

## Features

- Interactive message input and message history
- Custom grid-based drone font loaded from a comma-separated values (CSV) file
- Automatic word wrapping and configurable message display layout
- Real-time, prefix-aware word prediction
- Configurable typing preview timeout
- Editor and free-flight camera modes
- Dear ImGui configuration and debugging panels

## Technology Stack

- C++20
- CMake 3.20 or later
- raylib 6.0
- Dear ImGui 1.92.8
- rlImGui for raylib 6.0
- nlohmann/json (JSON for Modern C++)

## Build and Run

The current CMake configuration targets Windows with a locally installed raylib static library. Install a compatible C++ compiler, CMake, and Ninja.

The dependencies are expected at:

```text
C:/raylib/
├── include/
├── lib/
│   └── libraylib.a
├── imgui-1.92.8/
└── rlImGui-Raylib_6_0/
```

Update `RAYLIB_ROOT` in `CMakeLists.txt` if using a different installation directory.

```bash
git clone https://github.com/chang4oh/SMS.git
cd SMS
cmake -S . -B build -G Ninja -DCMAKE_CXX_COMPILER=g++
cmake --build build
cd build
./SMS.exe
```

The build automatically copies the `assets/` directory beside the executable. Run the application from that directory to ensure the font and prediction files are loaded.

## Usage

Click the message input box and type a message. The display previews the active text on the last line, and the prediction panel displays up to five suggested words with scores. Press Enter to commit the message to the local history.

| Input | Action |
| --- | --- |
| Left click on input box | Focus message input |
| Backspace | Delete the last character |
| Enter | Submit message to local history |
| W / A / S / D | Move camera |
| Space / Left Ctrl | Move camera up / down |
| Left Shift | Increase camera speed |
| Hold right mouse button | Rotate camera |
| Mouse wheel | Adjust movement speed |
| Tab | Switch editor / fly camera mode |
| R | Reset world view |

Click outside the input box to return keyboard focus to camera controls.

### Default Display Configuration

| Setting | Default |
| --- | --- |
| Window size | 1600 × 900 |
| Characters per line | 10 |
| Display lines | 3 |
| Input preview timeout | 15 seconds |
| Configured drone count | 300 |
| Glyph cell size | 12 pixels |

The **SMS Config** panel exposes layout, timeout, cell size, and drone count settings. The drone count is currently a configuration parameter, not an enforced physical drone limit.

## System Architecture

```mermaid
flowchart LR
    A[Message input] --> B[Display model]
    A --> C[Prediction service]
    C --> D[Word predictor]
    E[Drone font CSV] --> F[Display renderer]
    B --> F
    D --> C
    C --> F
    F --> G[2D display preview]
```

### Major Components

| Component | Responsibility |
| --- | --- |
| Application | Initializes dependencies and coordinates the update, render, and shutdown loop. |
| CameraController | Handles camera navigation and editor/fly movement modes. |
| SmsDisplayModel | Maintains typing state, message history, word wrapping, and visible lines. |
| DroneFont | Loads character glyphs and their active grid cells from CSV. |
| WordPredictor | Ranks candidate words using unigram and bigram frequencies with add-one smoothing. |
| PredictionService | Extracts the input prefix and context, refreshes ranked suggestions, and computes a greedy continuation. |
| DisplayRenderer | Draws the 3D grid, 2D glyph preview, and prediction list. |
| DebugUI | Provides interactive configuration controls and diagnostic information. |
| ProjectSettings / Types | Defines default configuration and shared data structures. |

### Word Prediction

The predictor uses frequency data from `assets/word_predictions.json`. It combines unigram (single-word) and bigram (two-word sequence) probabilities:

```text
score = 0.15 × P(word) + 0.85 × P(word | previous_word)
```

Candidates are filtered by the current typed prefix and sorted by score. The five highest-scoring candidates are displayed.

## Project Structure

```text
SMS/
├── CMakeLists.txt
├── README.md
├── assets/
│   ├── drone_font_clean.csv
│   ├── json.hpp
│   └── word_predictions.json
├── include/
│   ├── app/Application.h
│   ├── camera/CameraController.h
│   ├── core/
│   │   ├── ProjectSettings.h
│   │   └── Types.h
│   ├── display/SmsDisplayModel.h
│   ├── predict/
│   │   ├── PredictionService.h
│   │   └── WordPredictor.h
│   ├── render/DisplayRenderer.h
│   ├── text/DroneFont.h
│   └── ui/DebugUI.h
└── src/
    ├── main.cpp
    ├── app/Application.cpp
    ├── camera/CameraController.cpp
    ├── display/SmsDisplayModel.cpp
    ├── predict/
    │   ├── PredictionService.cpp
    │   └── WordPredictor.cpp
    ├── render/DisplayRenderer.cpp
    ├── text/DroneFont.cpp
    └── ui/DebugUI.cpp
```

## Development Status

The current prototype supports printable American Standard Code for Information Interchange (ASCII) input and local message processing. The 3D workspace currently renders a reference grid; physical drone positions and flight are not yet implemented.

Future research and development:

- Translate character glyphs into 3D drone formations.
- Implement drone allocation and formation transitions.
- Develop collision constraints and trajectory planning.
- Use word prediction to investigate anticipatory drone movement.
- Evaluate display readability, transition latency, and simulation performance.
- Integrate real-time audience input.

## Dependencies

- [raylib](https://github.com/raysan5/raylib)
- [Dear ImGui](https://github.com/ocornut/imgui)
- [rlImGui](https://github.com/raylib-extras/rlImGui)
- [nlohmann/json](https://github.com/nlohmann/json)
