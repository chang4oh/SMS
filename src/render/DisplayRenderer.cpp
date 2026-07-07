#include "../include/render/DisplayRenderer.h"
#include "../include/display/SmsDisplayModel.h"
#include "../include/predict/PredictionService.h"
#include "../include/text/DroneFont.h"
#include "raylib.h"

namespace sms {

void DisplayRenderer::Draw3DWorld() {
    DrawGrid(20, 5.0f);
}

void DisplayRenderer::Draw2DDisplay(const ProjectSettings& settings,
                                    const DroneFont& font,
                                    const SmsDisplayModel& display,
                                    const PredictionService& prediction) const {
    const int originX = 40;
    const int originY = 40;
    const int boxW = 780;
    const int boxH = 320;

    DrawRectangleLines(originX, originY, boxW, boxH, settings.borderColor);
    DrawText("SMS display preview", originX, originY - 28, 24, RAYWHITE);

    float cursorY = static_cast<float>(originY + 20);
    for (const auto& line : display.GetRenderedLines()) {
        float cursorX = static_cast<float>(originX + 20);
        std::string text = line.text;
        for (char c : text) {
            const Glyph* glyph = font.Find(c);
            if (!glyph) continue;
            for (const auto& cell : glyph->activeCells) {
                float x = cursorX + cell.col * settings.cellPixelSize;
                float y = cursorY + cell.row * settings.cellPixelSize;
                DrawRectangleRounded({x, y, settings.cellPixelSize - 2.0f, settings.cellPixelSize - 2.0f}, 0.3f, 4, settings.activeColor);
            }
            cursorX += glyph->cols * settings.cellPixelSize + settings.glyphSpacing + settings.cellPixelSize;
        }
        cursorY += 7.0f * settings.cellPixelSize + settings.lineSpacing;
    }

    int px = originX + 840;
    int py = originY;
    DrawText("Predictions", px, py, 24, settings.predictionColor);
    py += 40;
    for (const auto& candidate : prediction.GetCandidates()) {
        DrawText(TextFormat("%s  %.4f", candidate.word.c_str(), candidate.score), px, py, 20, settings.predictionColor);
        py += 26;
    }
}

} // namespace sms