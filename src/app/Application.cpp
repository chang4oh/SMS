#include "../include/app/Application.h"
#include "imgui.h"
#include "raylib.h"
#include "rlImGui.h"

namespace sms {

static Rectangle GetSmsInputBoxRect() {
    return Rectangle{40.0f, 380.0f, 780.0f, 56.0f};
}

void Application::Initialize() {
    // SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_VSYNC_HINT | FLAG_WINDOW_RESIZABLE);
    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_WINDOW_RESIZABLE);
    InitWindow(settings_.screenWidth, settings_.screenHeight, settings_.windowTitle.c_str());
    SetTargetFPS(settings_.targetFps);

    rlImGuiSetup(true);
    ImGuiIO& io = ImGui::GetIO();
    io.FontGlobalScale = 2.0f;
    ImGui::GetStyle().ScaleAllSizes(2.0f);

    Camera3D camera{};
    camera.position = {60.0f, 40.0f, 60.0f};
    camera.target = {0.0f, 0.0f, 0.0f};
    camera.up = {0.0f, 1.0f, 0.0f};
    camera.fovy = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;
    cameraController_.Initialize(camera);

    droneFont_.LoadCsv(settings_.fontCsvPath);
    predictionService_.Load(settings_.predictorJsonPath);
    displayModel_.InitializeDemoState();

    initialized_ = true;
}

void Application::Update(float dt) {
    if (!initialized_) return;

    ImGuiIO& io = ImGui::GetIO();
    Rectangle inputBox = GetSmsInputBoxRect();
    double now = GetTime();

    bool textChanged = false;
    if (!io.WantCaptureMouse) {
        textChanged = displayModel_.HandleTextInput(inputBox, io.WantCaptureKeyboard, now);
    }

    if (!displayModel_.IsInputFocused() && !io.WantCaptureKeyboard) {
        cameraController_.Update(dt);
    } else if (!io.WantCaptureKeyboard && IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
        cameraController_.Update(dt);
    }

    bool layoutChanged = displayModel_.Update(settings_, now);

    if (textChanged) {
        predictionService_.Refresh(displayModel_.GetActiveInputText());
    }

    (void)layoutChanged;
}

void Application::Render() {
    BeginDrawing();
    ClearBackground(settings_.backgroundColor);

    BeginMode3D(cameraController_.GetCamera());
    renderer_.Draw3DWorld();
    EndMode3D();

    renderer_.Draw2DDisplay(settings_, droneFont_, displayModel_, predictionService_);

    Rectangle inputBox = GetSmsInputBoxRect();
    DrawRectangleRounded(inputBox, 0.15f, 8, Fade(BLACK, 0.25f));
    DrawRectangleLinesEx(inputBox, 2.0f, displayModel_.IsInputFocused() ? ORANGE : LIGHTGRAY);

    const std::string& inputText = displayModel_.GetActiveInputText();
    if (inputText.empty()) {
        DrawText("Click here to type...", (int)inputBox.x + 12, (int)inputBox.y + 14, 24,
                 displayModel_.IsInputFocused() ? RAYWHITE : GRAY);
    } else {
        DrawText(inputText.c_str(), (int)inputBox.x + 12, (int)inputBox.y + 14, 24, RAYWHITE);
    }

    rlImGuiBegin();
    debugUI_.Draw(settings_, cameraController_, droneFont_, displayModel_, predictionService_);
    rlImGuiEnd();

    DrawFPS(10, 10);
    DrawText("Click input box to type. RMB to look around. Enter sends.", 10, 36, 20, LIGHTGRAY);
    EndDrawing();
}

void Application::Shutdown() {
    EnableCursor();
    rlImGuiShutdown();
    CloseWindow();
}

int Application::Run() {
    Initialize();
    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        Update(dt);
        Render();
    }
    Shutdown();
    return 0;
}

} // namespace sms