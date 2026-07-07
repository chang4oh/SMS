#pragma once

#include "raylib.h"
#include <string>

namespace sms {

    struct ProjectSettings {
        int screenWidth = 1600;
        int screenHeight = 900;
        int targetFps = 1000;
        std::string windowTitle = "SMS Drone Show - Modular";

        std::string fontCsvPath = "assets/drone_font_clean.csv";
        std::string predictorJsonPath = "assets/word_predictions.json";

        int charsPerLine = 10;
        int lineCount = 3;
        bool inputOnlyOnLastLine = true;
        float inputTimeoutSeconds = 15.0f;

        int droneCount = 300;
        float cellPixelSize = 12.0f;
        float glyphSpacing = 2.0f;
        float lineSpacing = 14.0f;

        Color backgroundColor = {20, 20, 30, 255};
        Color gridOffColor = {55, 55, 70, 255};
        Color activeColor = ORANGE;
        Color predictionColor = SKYBLUE;
        Color borderColor = {180, 180, 200, 255};
    };

} // namespace sms