#pragma once

namespace sms {

    struct ProjectSettings;
    class CameraController;
    class DroneFont;
    class SmsDisplayModel;
    class PredictionService;

    class DebugUI {
    public:
        void Draw(ProjectSettings& settings,
                  CameraController& camera,
                  const DroneFont& font,
                  SmsDisplayModel& display,
                  const PredictionService& prediction) const;
    };

} // namespace sms