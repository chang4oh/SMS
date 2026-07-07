#pragma once

#include "../include/core/ProjectSettings.h"
#include "../include/core/Types.h"
#include "raylib.h"
#include <string>
#include <vector>

namespace sms {

    class SmsDisplayModel {
    public:
        void InitializeDemoState();
        bool HandleTextInput(const Rectangle& inputBox, bool keyboardBlockedByUi, double now);
        bool Update(const ProjectSettings& settings, double now);

        const std::vector<MessageLine>& GetRenderedLines() const { return renderedLines_; }
        const std::string& GetActiveInputText() const { return activeInput_.text; }
        const std::vector<MessageLine>& GetMessageHistory() const { return messageHistory_; }
        bool IsInputFocused() const { return inputFocused_; }

        void MarkLayoutDirty() { layoutDirty_ = true; }

    private:
        void RebuildRenderedLines(const ProjectSettings& settings, double now);
        std::vector<std::string> WrapText(const std::string& text, int charsPerLine) const;
        bool ComputeShowInput(double now, const ProjectSettings& settings) const;

        std::vector<MessageLine> messageHistory_;
        TypingState activeInput_;
        std::vector<MessageLine> renderedLines_;
        bool inputFocused_ = false;

        bool layoutDirty_ = true;
        bool lastShowInputState_ = false;
    };

} // namespace sms