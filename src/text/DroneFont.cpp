#include "../include/text/DroneFont.h"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

namespace sms {
namespace {

std::vector<std::string> SplitCsvLoose(const std::string& line) {
    std::vector<std::string> out;
    std::stringstream ss(line);
    std::string part;
    while (std::getline(ss, part, ',')) out.push_back(part);
    return out;
}

bool ToBool(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
    return s == "TRUE" || s == "1";
}

bool ToInt(const std::string& s, int& value) {
    try {
        value = std::stoi(s);
        return true;
    } catch (...) {
        return false;
    }
}

char DecodeCharacter(const std::vector<std::string>& t) {
    if (t.size() >= 2 && t[1] == "?") return '?';
    if (t.size() >= 2 && t[1].size() == 1) return t[1][0];

    if (t.size() >= 3) {
        int code = 0;
        if (ToInt(t[2], code) && code >= 0 && code <= 255) {
            return static_cast<char>(code);
        }
    }

    return '?';
}

bool ParsePreferred(const std::vector<std::string>& t, GlyphCell& cell, int& rows, int& cols, char& ch, int& code) {
    if (t.size() < 8) return false;

    int row = 0, col = 0, r = 0, c = 0, charCode = 0;
    if (!ToInt(t[2], charCode)) return false;
    if (!ToInt(t[3], r)) return false;
    if (!ToInt(t[4], c)) return false;
    if (!ToInt(t[5], row)) return false;
    if (!ToInt(t[6], col)) return false;

    rows = r;
    cols = c;
    code = charCode;
    ch = DecodeCharacter(t);
    cell = {row, col, ToBool(t[7])};
    return true;
}

bool ParseFallbackTail(const std::vector<std::string>& t, GlyphCell& cell, int& rows, int& cols, char& ch, int& code) {
    if (t.size() < 7) return false;

    int n = (int)t.size();
    int charCode = 0, r = 0, c = 0, row = 0, col = 0;
    if (!ToInt(t[n - 6], charCode)) return false;
    if (!ToInt(t[n - 5], r)) return false;
    if (!ToInt(t[n - 4], c)) return false;
    if (!ToInt(t[n - 3], row)) return false;
    if (!ToInt(t[n - 2], col)) return false;

    rows = r;
    cols = c;
    code = charCode;
    ch = (char)charCode;
    cell = {row, col, ToBool(t[n - 1])};
    return true;
}

} // namespace

bool DroneFont::LoadCsv(const std::string& path) {
    glyphs_.clear();
    rawLines_.clear();

    std::ifstream in(path);
    if (!in.is_open()) {
        loaded_ = false;
        return false;
    }

    std::string line;
    bool first = true;
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        rawLines_.push_back(line);

        if (first) {
            first = false;
            continue;
        }

        auto tokens = SplitCsvLoose(line);
        GlyphCell cell{};
        int rows = 0, cols = 0, code = 63;
        char ch = '?';

        bool ok = ParsePreferred(tokens, cell, rows, cols, ch, code);
        if (!ok) ok = ParseFallbackTail(tokens, cell, rows, cols, ch, code);
        if (!ok) continue;

        Glyph& glyph = glyphs_[ch];
        glyph.character = ch;
        glyph.charCode = code;
        glyph.rows = rows;
        glyph.cols = cols;
        glyph.key = std::string(1, ch);
        if (cell.on) glyph.activeCells.push_back(cell);
    }

    loaded_ = !glyphs_.empty();
    return loaded_;
}

const Glyph* DroneFont::Find(char c) const {
    auto it = glyphs_.find(c);
    if (it != glyphs_.end()) return &it->second;

    char upper = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    it = glyphs_.find(upper);
    if (it != glyphs_.end()) return &it->second;

    char lower = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    it = glyphs_.find(lower);
    if (it != glyphs_.end()) return &it->second;

    return FallbackGlyph();
}

const Glyph* DroneFont::FallbackGlyph() const {
    auto it = glyphs_.find('?');
    return it == glyphs_.end() ? nullptr : &it->second;
}

} // namespace sms