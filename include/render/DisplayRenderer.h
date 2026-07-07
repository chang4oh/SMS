#pragma once

#include "../include/core/ProjectSettings.h"

namespace sms {

    class DroneFont;
    class SmsDisplayModel;
    class PredictionService;

    class DisplayRenderer {
    public:
        void Draw3DWorld();
        void Draw2DDisplay(const ProjectSettings& settings,
                           const DroneFont& font,
                           const SmsDisplayModel& display,
                           const PredictionService& prediction) const;
    };

} // namespace sms