#include "../include/ui/DebugUI.h"
#include "../include/camera/CameraController.h"
#include "../include/core/ProjectSettings.h"
#include "../include/display/SmsDisplayModel.h"
#include "../include/predict/PredictionService.h"
#include "../include/text/DroneFont.h"
#include "imgui.h"

namespace sms {

    void DebugUI::Draw(ProjectSettings& settings,
                       CameraController& camera,
                       const DroneFont& font,
                       SmsDisplayModel& display,
                       const PredictionService& prediction) const {
        camera.DrawImGuiControls();

        ImGui::Begin("SMS Config");
        ImGui::SliderInt("Chars / Line", &settings.charsPerLine, 4, 20);
        ImGui::SliderInt("Line Count", &settings.lineCount, 1, 6);
        ImGui::Checkbox("Input Only On Last Line", &settings.inputOnlyOnLastLine);
        ImGui::SliderFloat("Input Timeout", &settings.inputTimeoutSeconds, 1.0f, 30.0f);
        ImGui::SliderInt("Drone Count", &settings.droneCount, 50, 1000);
        ImGui::SliderFloat("Cell Pixel Size", &settings.cellPixelSize, 6.0f, 24.0f);
        ImGui::Text("Font loaded: %s", font.IsLoaded() ? "Yes" : "No");
        ImGui::Text("Glyph count: %d", static_cast<int>(font.GlyphCount()));
        ImGui::Text("Input: %s", display.GetActiveInputText().c_str());
        ImGui::Text("Predictions loaded: %s", prediction.IsLoaded() ? "Yes" : "No");
        ImGui::End();
    }

} // namespace sms