// array_generator.h
#ifndef ARRAY_GENERATOR_H
#define ARRAY_GENERATOR_H

#include <vector>
#include <random>
#include <algorithm>
#include <cassert>

class ArrayGenerator {
public:
    ArrayGenerator(size_t master_len = 100000, int random_min = 0, int random_max = 6000, unsigned int seed = 42)
        : master_len_(master_len), rng_(seed), dist_(random_min, random_max)
    {
        assert(master_len_ >= 1);
        generateAllMasters();
    }

    std::vector<int> getRandomPrefix(size_t size) const {
        return prefixFrom(master_random_, size);
    }

    std::vector<int> getReversedPrefix(size_t size) const {
        return prefixFrom(master_reversed_, size);
    }

    std::vector<int> getNearlySortedPrefix(size_t size) const {
        return prefixFrom(master_nearly_, size);
    }

    void reseed(unsigned int seed) {
        rng_.seed(seed);
        generateAllMasters();
    }

private:
    size_t master_len_;
    mutable std::mt19937 rng_;
    std::uniform_int_distribution<int> dist_;

    std::vector<int> master_random_;
    std::vector<int> master_reversed_;
    std::vector<int> master_nearly_;

    void generateAllMasters() {

        master_random_.assign(master_len_, 0);
        for (size_t i = 0; i < master_len_; ++i) master_random_[i] = dist_(rng_);

        master_reversed_ = master_random_;
        std::sort(master_reversed_.begin(), master_reversed_.end(), std::greater<int>());


        master_nearly_ = master_random_;
        std::sort(master_nearly_.begin(), master_nearly_.end()); 


        size_t swaps = std::max<size_t>(1, master_len_ / 1000);
        std::uniform_int_distribution<size_t> idx_dist(0, master_len_ - 1);
        for (size_t s = 0; s < swaps; ++s) {
            size_t i = idx_dist(rng_);
            size_t j = idx_dist(rng_);
            std::swap(master_nearly_[i], master_nearly_[j]);
        }
    }

    std::vector<int> prefixFrom(const std::vector<int>& master, size_t size) const {
        assert(size <= master.size());
        return std::vector<int>(master.begin(), master.begin() + size);
    }
};

#endif 
