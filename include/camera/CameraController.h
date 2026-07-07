#pragma once

#include "raylib.h"

namespace sms {

    enum class CameraMoveMode {
        Editor = 0,
        Fly = 1
    };

    class CameraController {
    public:
        void Initialize(const Camera3D& initialCamera);
        void Update(float dt);
        void DrawImGuiControls();
        void ResetWorldView();

        Camera3D& GetCamera() { return camera_; }
        const Camera3D& GetCamera() const { return camera_; }

    private:
        void UpdateVectors();
        void UpdateMouse();
        void UpdateMovement(float dt);
        void UpdateSpeed();
        void UpdateMovementEditor(float speed);
        void UpdateMovementFly(float speed);

        Camera3D camera_{};
        float yaw_ = 0.0f;
        float pitch_ = 0.0f;
        float moveSpeed_ = 20.0f;
        float sprintMultiplier_ = 4.0f;
        float minSpeed_ = 1.0f;
        float maxSpeed_ = 100.0f;
        float mouseSensitivity_ = 0.10f;
        float minFov_ = 20.0f;
        float maxFov_ = 90.0f;
        bool rotatingView_ = false;
        CameraMoveMode moveMode_ = CameraMoveMode::Editor;
        Vector3 forward_{1.0f, 0.0f, 0.0f};
        Vector3 right_{0.0f, 0.0f, 1.0f};
        Vector3 up_{0.0f, 1.0f, 0.0f};
    };

} // namespace sms