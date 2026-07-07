#pragma once

#include <string>
#include <vector>

namespace sms {

    struct GlyphCell {
        int row = 0;
        int col = 0;
        bool on = false;
    };

    struct Glyph {
        std::string key;
        char character = '?';
        int charCode = 63;
        int rows = 0;
        int cols = 0;
        std::vector<GlyphCell> activeCells;
    };

    struct MessageLine {
        std::string author;
        std::string text;
    };

    struct TypingState {
        std::string author;
        std::string text;
        double lastTypedTime = -1000.0;
        bool active = false;
    };

    struct PredictionCandidate {
        std::string word;
        double score = 0.0;
    };

} // namespace sms