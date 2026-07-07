#include "../include/predict/WordPredictor.h"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include "../assets/json.hpp"

using json = nlohmann::json;

bool WordPredictor::load_from_json(const std::string& filepath) {
    std::ifstream file(filepath);
    if (!file.is_open()) return false;

    json j;
    try {
        file >> j;
    } catch (json::parse_error& e) {
        std::cerr << "JSON Parse Error: " << e.what() << std::endl;
        return false;
    }

    total_ = 0;
    unigram_.clear();
    bigram_.clear();

    for (auto& [word, count] : j["unigrams"].items()) {
        int c = count.get<int>();
        unigram_[word] = c;
        total_ += c;
    }

    for (auto& [current_word, next_words_obj] : j["bigrams"].items()) {
        for (auto& [next_word, count] : next_words_obj.items()) {
            bigram_[current_word][next_word] = count.get<int>();
        }
    }

    return true;
}

std::vector<std::pair<std::string, double>> WordPredictor::predict_next(const std::string& context, int k, const std::string& prefix) const {
    auto ctx = tokenize(context);
    const std::string p1 = ctx.size() >= 1 ? ctx.back() : "";

    const size_t V = unigram_.empty() ? 1 : unigram_.size();
    const long long N = total_ == 0 ? 1 : total_;

    auto sc_uni = [&](const std::string& w) -> double {
        auto it = unigram_.find(w);
        return ((it != unigram_.end() ? it->second : 0) + 1.0) / (N + static_cast<long long>(V));
    };

    auto sc_bi = [&](const std::string& prev, const std::string& w) -> double {
        auto it = bigram_.find(prev);
        if (it == bigram_.end()) return sc_uni(w);
        int tot = 0;
        for (auto& kv : it->second) tot += kv.second;
        auto jt = it->second.find(w);
        return ((jt != it->second.end() ? jt->second : 0) + 1.0) / (tot + static_cast<int>(V));
    };

    constexpr double W1 = 0.15;
    constexpr double W2 = 0.85;
    std::vector<std::pair<std::string, double>> out;
    out.reserve(unigram_.size());

    for (auto& [w, cnt] : unigram_) {
        (void)cnt;
        if (!prefix.empty()) {
            if (w.size() < prefix.size()) continue;
            if (w.compare(0, prefix.size(), prefix) != 0) continue;
        }
        double score = W1 * sc_uni(w) + W2 * sc_bi(p1, w);
        out.push_back({w, score});
    }

    int take = std::min<int>(static_cast<int>(out.size()), k);
    std::partial_sort(out.begin(), out.begin() + take, out.end(), [](const auto& a, const auto& b) {
        return a.second > b.second;
    });
    if (static_cast<int>(out.size()) > k) out.resize(k);
    return out;
}

std::vector<std::string> WordPredictor::complete_sentence(const std::string& context, int steps) const {
    std::vector<std::string> result;
    std::string ctx = context;
    for (int i = 0; i < steps; ++i) {
        auto p = predict_next(ctx, 1);
        if (p.empty()) break;
        if (!result.empty() && p[0].first == result.back()) break;
        result.push_back(p[0].first);
        ctx += ' ' + p[0].first;
    }
    return result;
}

std::vector<std::string> WordPredictor::tokenize(const std::string& t) {
    std::vector<std::string> toks;
    std::string w;
    for (unsigned char c : t) {
        if (std::isalpha(c) || c == '\'') w += static_cast<char>(std::tolower(c));
        else if (!w.empty()) {
            toks.push_back(w);
            w.clear();
        }
    }
    if (!w.empty()) toks.push_back(w);
    return toks;
}