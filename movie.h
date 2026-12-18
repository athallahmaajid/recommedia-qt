#pragma once
#include <string>
#include <vector>

struct Movie {
    int id = 0;
    std::string title;
    int year = 0;
    std::string genre;
    int duration = 0;      // menit
    double rating = 0.0;
    std::string director;
    std::vector<std::string> tags;
};

struct Relation {          // edge Graph (tak berarah)
    int a = 0, b = 0;
    int weight = 1;        // 1..3, makin besar makin mirip
    std::string reason;
};
