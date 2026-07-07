#include "../include/camera/CameraController.h"
#include "imgui.h"
#include "raymath.h"
#include <cmath>

namespace sms {

void CameraController::Initialize(const Camera3D& initialCamera) {
    camera_ = initialCamera;
    Vector3 dir = Vector3Normalize(Vector3Subtract(camera_.target, camera_.position));
    pitch_ = RAD2DEG * asinf(dir.y);
    yaw_ = RAD2DEG * atan2f(dir.z, dir.x);
    UpdateVectors();
}

void CameraController::ResetWorldView() {
    camera_.position = {60.0f, 40.0f, 60.0f};
    camera_.target = {0.0f, 0.0f, 0.0f};
    camera_.up = {0.0f, 1.0f, 0.0f};
    camera_.fovy = 45.0f;
    camera_.projection = CAMERA_PERSPECTIVE;
    Vector3 dir = Vector3Normalize(Vector3Subtract(camera_.target, camera_.position));
    pitch_ = RAD2DEG * asinf(dir.y);
    yaw_ = RAD2DEG * atan2f(dir.z, dir.x);
    UpdateVectors();
}

void CameraController::UpdateVectors() {
    float yawRad = DEG2RAD * yaw_;
    float pitchRad = DEG2RAD * pitch_;

    forward_.x = cosf(yawRad) * cosf(pitchRad);
    forward_.y = sinf(pitchRad);
    forward_.z = sinf(yawRad) * cosf(pitchRad);
    forward_ = Vector3Normalize(forward_);

    right_ = Vector3CrossProduct(forward_, {0.0f, 1.0f, 0.0f});
    if (Vector3LengthSqr(right_) <= 0.000001f) right_ = {1.0f, 0.0f, 0.0f};
    else right_ = Vector3Normalize(right_);

    up_ = Vector3Normalize(Vector3CrossProduct(right_, forward_));
}

void CameraController::UpdateMouse() {
    bool wantRotate = IsMouseButtonDown(MOUSE_BUTTON_RIGHT);

    if (wantRotate && !rotatingView_) {
        rotatingView_ = true;
        DisableCursor();
        GetMouseDelta();
    } else if (!wantRotate && rotatingView_) {
        rotatingView_ = false;
        EnableCursor();
    }

    if (!rotatingView_) return;

    Vector2 delta = GetMouseDelta();
    yaw_ += delta.x * mouseSensitivity_;
    pitch_ -= delta.y * mouseSensitivity_;
    if (pitch_ > 89.0f) pitch_ = 89.0f;
    if (pitch_ < -89.0f) pitch_ = -89.0f;
}

void CameraController::UpdateMovementEditor(float speed) {
    Vector3 moveForward = forward_;
    moveForward.y = 0.0f;
    if (Vector3LengthSqr(moveForward) > 0.000001f) moveForward = Vector3Normalize(moveForward);

    Vector3 moveRight = right_;
    moveRight.y = 0.0f;
    if (Vector3LengthSqr(moveRight) > 0.000001f) moveRight = Vector3Normalize(moveRight);

    if (IsKeyDown(KEY_W)) camera_.position = Vector3Add(camera_.position, Vector3Scale(moveForward, speed));
    if (IsKeyDown(KEY_S)) camera_.position = Vector3Subtract(camera_.position, Vector3Scale(moveForward, speed));
    if (IsKeyDown(KEY_A)) camera_.position = Vector3Subtract(camera_.position, Vector3Scale(moveRight, speed));
    if (IsKeyDown(KEY_D)) camera_.position = Vector3Add(camera_.position, Vector3Scale(moveRight, speed));
    if (IsKeyDown(KEY_SPACE)) camera_.position.y += speed;
    if (IsKeyDown(KEY_LEFT_CONTROL)) camera_.position.y -= speed;
}

void CameraController::UpdateMovementFly(float speed) {
    if (IsKeyDown(KEY_W)) camera_.position = Vector3Add(camera_.position, Vector3Scale(forward_, speed));
    if (IsKeyDown(KEY_S)) camera_.position = Vector3Subtract(camera_.position, Vector3Scale(forward_, speed));
    if (IsKeyDown(KEY_A)) camera_.position = Vector3Subtract(camera_.position, Vector3Scale(right_, speed));
    if (IsKeyDown(KEY_D)) camera_.position = Vector3Add(camera_.position, Vector3Scale(right_, speed));
    if (IsKeyDown(KEY_SPACE)) camera_.position = Vector3Add(camera_.position, Vector3Scale(up_, speed));
    if (IsKeyDown(KEY_LEFT_CONTROL)) camera_.position = Vector3Subtract(camera_.position, Vector3Scale(up_, speed));
}

void CameraController::UpdateMovement(float dt) {
    float speed = moveSpeed_;
    if (IsKeyDown(KEY_LEFT_SHIFT)) speed *= sprintMultiplier_;
    speed *= dt;

    if (moveMode_ == CameraMoveMode::Fly) UpdateMovementFly(speed);
    else UpdateMovementEditor(speed);
}

void CameraController::UpdateSpeed() {
    float wheel = GetMouseWheelMove();
    if (wheel == 0.0f) return;
    moveSpeed_ += wheel;
    moveSpeed_ = Clamp(moveSpeed_, minSpeed_, maxSpeed_);
}

void CameraController::Update(float dt) {
    if (IsKeyPressed(KEY_TAB)) {
        moveMode_ = moveMode_ == CameraMoveMode::Editor ? CameraMoveMode::Fly : CameraMoveMode::Editor;
    }
    if (IsKeyPressed(KEY_R)) ResetWorldView();

    UpdateMouse();
    UpdateVectors();
    UpdateMovement(dt);
    UpdateSpeed();

    camera_.target = Vector3Add(camera_.position, forward_);
    camera_.up = up_;
    camera_.fovy = Clamp(camera_.fovy, minFov_, maxFov_);
}

void CameraController::DrawImGuiControls() {
    ImGui::Begin("Camera");
    ImGui::Text("RMB hold = rotate view");
    ImGui::Text("TAB = switch movement mode");
    ImGui::Text("R = reset world view");
    const char* modeLabel = moveMode_ == CameraMoveMode::Fly ? "Fly" : "Editor";
    ImGui::Text("Mode: %s", modeLabel);
    ImGui::Text("Rotating: %s", rotatingView_ ? "Yes" : "No");
    if (ImGui::Button("Toggle Move Mode")) {
        moveMode_ = moveMode_ == CameraMoveMode::Editor ? CameraMoveMode::Fly : CameraMoveMode::Editor;
    }
    if (ImGui::Button("Reset World View")) {
        ResetWorldView();
    }
    ImGui::SliderFloat("Move Speed", &moveSpeed_, minSpeed_, maxSpeed_);
    ImGui::SliderFloat("Mouse Sensitivity", &mouseSensitivity_, 0.01f, 1.0f);
    ImGui::SliderFloat("Sprint Multiplier", &sprintMultiplier_, 1.0f, 10.0f);
    ImGui::SliderFloat("FOV", &camera_.fovy, minFov_, maxFov_);
    ImGui::Text("Position: %.2f %.2f %.2f", camera_.position.x, camera_.position.y, camera_.position.z);
    ImGui::End();
}

} // namespace sms