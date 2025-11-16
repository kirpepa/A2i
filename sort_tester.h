#ifndef SORT_TESTER_H
#define SORT_TESTER_H

#include "sorts.h"
#include "array_generator.h"

#include <chrono>
#include <string>
#include <fstream>
#include <numeric>
#include <cmath>
#include <filesystem>
#include <iostream>
#include <sstream>
#include <iomanip>
#include <algorithm>

namespace fs = std::filesystem;

class SortTester {
public:
    SortTester(const std::string& out_dir = "results") : out_dir_(out_dir) {
        if (!fs::exists(out_dir_)) fs::create_directory(out_dir_);
    }

    void runAll(const ArrayGenerator& gen,
                size_t start = 500, size_t end = 100000, size_t step = 100,
                size_t runs = 5,
                const std::vector<size_t>& thresholds = {5,10,20,30,50})
    {
        std::vector<std::string> types = {"random", "reversed", "nearly"};
        for (const auto& t : types) {
            std::string fname = fmtFilename("merge", t, 0);
            std::ofstream ofs(out_dir_ + "/" + fname);
            writeCSVHeader(ofs, /*isHybrid=*/false);
            for (size_t n = start; n <= end; n += step) {
                auto base = pickBase(gen, t, n);
                auto durations = measureRuns([&](std::vector<int> arr){ mergeSort(arr); }, base, runs);
                writeCSVLine(ofs, n, durations, /*threshold=*/0);
            }
            std::cout << "Wrote " << out_dir_ << "/" << fname << "\n";
        }

        for (size_t th : thresholds) {
            for (const auto& t : types) {
                std::string fname = fmtFilename("hybrid", t, th);
                std::ofstream ofs(out_dir_ + "/" + fname);
                writeCSVHeader(ofs, /*isHybrid=*/true);
                for (size_t n = start; n <= end; n += step) {
                    auto base = pickBase(gen, t, n);
                    auto durations = measureRuns([&](std::vector<int> arr){ hybridMergeSort(arr, th); }, base, runs);
                    writeCSVLine(ofs, n, durations, th);
                }
                std::cout << "Wrote " << out_dir_ << "/" << fname << "\n";
            }
        }
    }

private:
    std::string out_dir_;

    using SortFn = std::function<void(std::vector<int>&)>;

    std::vector<int> pickBase(const ArrayGenerator& gen, const std::string& type, size_t n) const {
        if (type == "random") return gen.getRandomPrefix(n);
        if (type == "reversed") return gen.getReversedPrefix(n);
        if (type == "nearly") return gen.getNearlySortedPrefix(n);
        return gen.getRandomPrefix(n);
    }

    std::vector<long long> measureRuns(const SortFn& sortFn, const std::vector<int>& base, size_t runs) const {
        std::vector<long long> durations;
        durations.reserve(runs);
        for (size_t r = 0; r < runs; ++r) {
            std::vector<int> work = base; 
            auto t1 = std::chrono::high_resolution_clock::now();
            sortFn(work);
            auto t2 = std::chrono::high_resolution_clock::now();
            auto us = std::chrono::duration_cast<std::chrono::microseconds>(t2 - t1).count();
            durations.push_back((long long)us);
        }
        return durations;
    }

    void writeCSVHeader(std::ofstream& ofs, bool isHybrid) const {
        if (isHybrid) ofs << "n,mean_us,median_us,stddev_us,runs,threshold\n";
        else ofs << "n,mean_us,median_us,stddev_us,runs\n";
    }

    void writeCSVLine(std::ofstream& ofs, size_t n, const std::vector<long long>& durations, size_t threshold) const {
        double mean = computeMean(durations);
        double median = computeMedian(durations);
        double stddev = computeStdDev(durations, mean);
        ofs << n << "," << std::fixed << std::setprecision(3) << mean << "," << median << "," << stddev << "," << durations.size();
        if (threshold > 0) ofs << "," << threshold;
        ofs << "\n";
    }

    std::string fmtFilename(const std::string& alg, const std::string& type, size_t threshold) const {
        std::ostringstream oss;
        if (alg == "merge") {
            oss << "merge_" << type << ".csv";
        } else {
            oss << "hybrid_" << type << "_th" << threshold << ".csv";
        }
        return oss.str();
    }

    static double computeMean(const std::vector<long long>& v) {
        if (v.empty()) return 0.0;
        double s = 0.0;
        for (auto x : v) s += x;
        return s / v.size();
    }

    static double computeMedian(std::vector<long long> v) {
        if (v.empty()) return 0.0;
        std::sort(v.begin(), v.end());
        size_t n = v.size();
        if (n % 2 == 1) return v[n/2];
        return 0.5 * (v[n/2 - 1] + v[n/2]);
    }

    static double computeStdDev(const std::vector<long long>& v, double mean) {
        if (v.size() <= 1) return 0.0;
        double s = 0.0;
        for (auto x : v) {
            double d = x - mean;
            s += d * d;
        }
        return std::sqrt(s / (v.size() - 1));
    }
};

#endif // SORT_TESTER_H
