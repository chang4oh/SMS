#pragma once

#include "../core/Types.h"
#include "../predict/WordPredictor.h"
#include <string>
#include <vector>

namespace sms {

    class PredictionService {
    public:
        bool Load(const std::string& path);
        void Refresh(const std::string& inputText);
        const std::vector<PredictionCandidate>& GetCandidates() const { return candidates_; }
        const std::vector<std::string>& GetGreedyContinuation() const { return greedyContinuation_; }
        bool IsLoaded() const { return loaded_; }

    private:
        static std::string CurrentPrefix(const std::string& inputText);
        static std::string StableContext(const std::string& inputText);

        bool loaded_ = false;
        WordPredictor predictor_;
        std::vector<PredictionCandidate> candidates_;
        std::vector<std::string> greedyContinuation_;
    };

} // namespace sms