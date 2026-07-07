#include "../../include/predict/PredictionService.h"
#include <cctype>

namespace sms {

    bool PredictionService::Load(const std::string& path) {
        loaded_ = predictor_.load_from_json(path);
        return loaded_;
    }

    std::string PredictionService::CurrentPrefix(const std::string& inputText) {
        std::string prefix;
        for (int i = static_cast<int>(inputText.size()) - 1; i >= 0; --i) {
            unsigned char c = static_cast<unsigned char>(inputText[i]);
            if (std::isalpha(c) || c == '\'') prefix.insert(prefix.begin(), static_cast<char>(std::tolower(c)));
            else break;
        }
        return prefix;
    }

    std::string PredictionService::StableContext(const std::string& inputText) {
        if (inputText.empty()) return {};
        if (std::isspace(static_cast<unsigned char>(inputText.back()))) return inputText;
        std::size_t lastSpace = inputText.find_last_of(" \t\n");
        if (lastSpace == std::string::npos) return {};
        return inputText.substr(0, lastSpace);
    }

    void PredictionService::Refresh(const std::string& inputText) {
        candidates_.clear();
        greedyContinuation_.clear();
        if (!loaded_) return;

        std::string prefix = CurrentPrefix(inputText);
        std::string context = StableContext(inputText);
        auto raw = predictor_.predict_next(context, 5, prefix);
        for (const auto& [word, score] : raw) {
            candidates_.push_back({word, score});
        }
        greedyContinuation_ = predictor_.complete_sentence(inputText, 3);
    }

} // namespace sms