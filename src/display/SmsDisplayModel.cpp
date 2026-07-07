#include "../include/display/SmsDisplayModel.h"
#include "raylib.h"
#include <algorithm>
#include <sstream>

namespace sms {

void SmsDisplayModel::InitializeDemoState() {
    messageHistory_ = {
        {"A", "where are you"},
        {"B", "on my way"},
        {"C", "meet at the display"},
        {"A", "sounds good"}
    };

    activeInput_.author = "You";
    activeInput_.text.clear();
    activeInput_.lastTypedTime = -1000.0;
    activeInput_.active = false;

    inputFocused_ = false;
    layoutDirty_ = true;
    lastShowInputState_ = false;
}

bool SmsDisplayModel::HandleTextInput(const Rectangle& inputBox, bool keyboardBlockedByUi, double now) {
    bool changed = false;

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        Vector2 mouse = GetMousePosition();
        bool newFocus = CheckCollisionPointRec(mouse, inputBox);
        if (newFocus != inputFocused_) {
            inputFocused_ = newFocus;
        }
    }

    if (!inputFocused_) return false;
    if (keyboardBlockedByUi) return false;

    int ch = GetCharPressed();
    while (ch > 0) {
        if (ch >= 32 && ch <= 126) {
            activeInput_.text.push_back(static_cast<char>(ch));
            activeInput_.lastTypedTime = now;
            activeInput_.active = true;
            changed = true;
        }
        ch = GetCharPressed();
    }

    if (IsKeyPressed(KEY_BACKSPACE) && !activeInput_.text.empty()) {
        activeInput_.text.pop_back();
        activeInput_.lastTypedTime = now;
        activeInput_.active = true;
        changed = true;
    }

    if (IsKeyPressed(KEY_ENTER) && !activeInput_.text.empty()) {
        messageHistory_.push_back({activeInput_.author, activeInput_.text});
        activeInput_.text.clear();
        activeInput_.lastTypedTime = -1000.0;
        activeInput_.active = false;
        inputFocused_ = false;
        changed = true;
    }

    if (changed) {
        layoutDirty_ = true;
    }

    return changed;
}

std::vector<std::string> SmsDisplayModel::WrapText(const std::string& text, int charsPerLine) const {
    std::vector<std::string> lines;
    if (charsPerLine <= 0) return lines;
    if (text.empty()) {
        lines.push_back("");
        return lines;
    }

    std::istringstream iss(text);
    std::string word;
    std::string currentLine;

    while (iss >> word) {
        if (currentLine.empty()) {
            if ((int)word.size() <= charsPerLine) {
                currentLine = word;
            } else {
                for (std::size_t i = 0; i < word.size(); i += (std::size_t)charsPerLine) {
                    std::string part = word.substr(i, (std::size_t)charsPerLine);
                    if ((int)part.size() == charsPerLine || i + (std::size_t)charsPerLine < word.size()) {
                        lines.push_back(part);
                    } else {
                        currentLine = part;
                    }
                }
            }
        } else {
            int proposed = (int)currentLine.size() + 1 + (int)word.size();
            if (proposed <= charsPerLine) {
                currentLine += " " + word;
            } else {
                lines.push_back(currentLine);
                if ((int)word.size() <= charsPerLine) {
                    currentLine = word;
                } else {
                    for (std::size_t i = 0; i < word.size(); i += (std::size_t)charsPerLine) {
                        std::string part = word.substr(i, (std::size_t)charsPerLine);
                        if ((int)part.size() == charsPerLine || i + (std::size_t)charsPerLine < word.size()) {
                            lines.push_back(part);
                        } else {
                            currentLine = part;
                        }
                    }
                }
            }
        }
    }

    if (!currentLine.empty()) lines.push_back(currentLine);
    if (lines.empty()) lines.push_back("");
    return lines;
}

bool SmsDisplayModel::ComputeShowInput(double now, const ProjectSettings& settings) const {
    return activeInput_.active &&
           ((now - activeInput_.lastTypedTime) <= settings.inputTimeoutSeconds);
}

void SmsDisplayModel::RebuildRenderedLines(const ProjectSettings& settings, double now) {
    renderedLines_.clear();

    std::vector<MessageLine> historyLines;
    for (const auto& msg : messageHistory_) {
        auto wrapped = WrapText(msg.text, settings.charsPerLine);
        for (const auto& part : wrapped) {
            historyLines.push_back({msg.author, part});
        }
    }

    bool showInput = ComputeShowInput(now, settings);
    int targetLines = std::max(1, settings.lineCount);

    if (!showInput || !settings.inputOnlyOnLastLine) {
        int start = std::max(0, (int)historyLines.size() - targetLines);
        renderedLines_.assign(historyLines.begin() + start, historyLines.end());

        while ((int)renderedLines_.size() < targetLines) {
            renderedLines_.insert(renderedLines_.begin(), {"", ""});
        }
        return;
    }

    int exchangeLines = std::max(0, targetLines - 1);
    int start = std::max(0, (int)historyLines.size() - exchangeLines);
    renderedLines_.assign(historyLines.begin() + start, historyLines.end());

    while ((int)renderedLines_.size() < exchangeLines) {
        renderedLines_.insert(renderedLines_.begin(), {"", ""});
    }

    auto inputWrapped = WrapText(activeInput_.text, settings.charsPerLine);
    renderedLines_.push_back({activeInput_.author, inputWrapped.empty() ? "" : inputWrapped.back()});
}

bool SmsDisplayModel::Update(const ProjectSettings& settings, double now) {
    bool showInput = ComputeShowInput(now, settings);
    if (showInput != lastShowInputState_) {
        lastShowInputState_ = showInput;
        layoutDirty_ = true;
    }

    if (!layoutDirty_) return false;

    RebuildRenderedLines(settings, now);
    layoutDirty_ = false;
    return true;
}

} // namespace sms