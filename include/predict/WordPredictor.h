#pragma once

#include <map>
#include <string>
#include <unordered_map>
#include <vector>

using WordMap = std::map<std::string, int>;

class WordPredictor {
public:
    WordPredictor() = default;
    bool load_from_json(const std::string& filepath);
    std::vector<std::pair<std::string, double>> predict_next(const std::string& context, int k = 5, const std::string& prefix = "") const;
    std::vector<std::string> complete_sentence(const std::string& context, int steps = 5) const;
    size_t vocab_size() const { return unigram_.size(); }

private:
    static std::vector<std::string> tokenize(const std::string& t);
    std::unordered_map<std::string, int> unigram_;
    std::unordered_map<std::string, WordMap> bigram_;
    long long total_ = 0;
};