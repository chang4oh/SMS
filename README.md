# SMS Drone
Author: Chang Oh<br>
Date of release: 7/06/26<br>
Software: Raylib 6.0, ImGui, G++ 20, CMake, Ubuntu, Clion, JSON for Modern C++<br>

## File Structure
```
output/sms_refactor/
├── CMakeLists.txt
├── README.md
├── assets/
│   ├── WordPredictor.cpp.reference
│   └── WordPredictor.hpp.reference
├── include/
│   ├── app/
│   │   └── Application.hpp
│   ├── camera/
│   │   └── CameraController.hpp
│   ├── core/
│   │   ├── ProjectSettings.hpp
│   │   └── Types.hpp
│   ├── display/
│   │   └── SmsDisplayModel.hpp
│   ├── predict/
│   │   ├── PredictionService.hpp
│   │   └── WordPredictor.hpp
│   ├── render/
│   │   └── DisplayRenderer.hpp
│   ├── text/
│   │   └── DroneFont.hpp
│   └── ui/
│       └── DebugUI.hpp
└── src/
├── app/
│   └── Application.cpp
├── camera/
│   └── CameraController.cpp
├── display/
│   └── SmsDisplayModel.cpp
├── main.cpp
├── predict/
│   ├── PredictionService.cpp
│   └── WordPredictor.cpp
├── render/
│   └── DisplayRenderer.cpp
├── text/
│   └── DroneFont.cpp
└── ui/
└── DebugUI.cpp
```