
#include <iostream>
#include <vector>
#include <string>
#include <cstring>

#include "array_generator.h"
#include "sort_tester.h"

int main(int argc, char** argv) {
    size_t master_len = 100000;
    size_t start = 500, end = 100000, step = 100;
    size_t runs = 5;
    unsigned int seed = 42;
    std::vector<size_t> thresholds = {5,10,20,30,50};
    std::string out_dir = "results";

    for (int i = 1; i < argc; ++i) {
        if (std::strcmp(argv[i], "--runs") == 0 && i + 1 < argc) { runs = std::stoul(argv[++i]); }
        else if (std::strcmp(argv[i], "--seed") == 0 && i + 1 < argc) { seed = (unsigned int)std::stoul(argv[++i]); }
        else if (std::strcmp(argv[i], "--out") == 0 && i + 1 < argc) { out_dir = argv[++i]; }
        else if (std::strcmp(argv[i], "--th") == 0 && i + 1 < argc) {
            thresholds.clear();
            std::string s = argv[++i];
            size_t pos = 0;
            while (pos < s.size()) {
                size_t comma = s.find(',', pos);
                if (comma == std::string::npos) comma = s.size();
                thresholds.push_back(std::stoul(s.substr(pos, comma - pos)));
                pos = comma + 1;
            }
        }
    }

    std::cout << "Parameters:\n";
    std::cout << " master_len=" << master_len << " start=" << start << " end=" << end << " step=" << step << "\n";
    std::cout << " runs=" << runs << " seed=" << seed << " out_dir=" << out_dir << "\n";
    std::cout << " thresholds:";
    for (auto t : thresholds) std::cout << " " << t;
    std::cout << "\n";

    ArrayGenerator gen(master_len, 0, 6000, seed);
    SortTester tester(out_dir);

    tester.runAll(gen, start, end, step, runs, thresholds);

    std::cout << "All done. CSV files are in directory: " << out_dir << "\n";
    return 0;
}
