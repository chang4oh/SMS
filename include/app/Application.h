#pragma once

#include "../include/camera/CameraController.h"
#include "../include/core/ProjectSettings.h"
#include "../include/display/SmsDisplayModel.h"
#include "../include/predict/PredictionService.h"
#include "../include/render/DisplayRenderer.h"
#include "../include/text/DroneFont.h"
#include "../include/ui/DebugUI.h"

namespace sms {

    class Application {
    public:
        int Run();

    private:
        void Initialize();
        void Update(float dt);
        void Render();
        void Shutdown();

        ProjectSettings settings_;
        CameraController cameraController_;
        DroneFont droneFont_;
        SmsDisplayModel displayModel_;
        PredictionService predictionService_;
        DisplayRenderer renderer_;
        DebugUI debugUI_;
        bool initialized_ = false;
    };

} // namespace sms