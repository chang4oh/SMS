#pragma once

#include "../include/core/Types.h"
#include <string>
#include <unordered_map>
#include <vector>

namespace sms {

    class DroneFont {
    public:
        bool LoadCsv(const std::string& path);
        const Glyph* Find(char c) const;
        const Glyph* FallbackGlyph() const;
        bool IsLoaded() const { return loaded_; }
        std::size_t GlyphCount() const { return glyphs_.size(); }

    private:
        bool loaded_ = false;
        std::unordered_map<char, Glyph> glyphs_;
        std::vector<std::string> rawLines_;
    };

} // namespace sms