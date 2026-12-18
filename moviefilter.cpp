#include "moviefilter.h"
#include <algorithm>
#include <cctype>
#include <set>
#include <sstream>

static std::string lower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c){ return std::tolower(c); });
    return s;
}

bool MovieFilter::matchesKeyword(const Movie& m, const std::string& keyword) {
    std::stringstream ss(lower(keyword)); std::string w;
    std::string hay = lower(m.title + " " + m.director + " " + m.genre);
    for (auto& t : m.tags) hay += " " + lower(t);
    while (ss >> w) if (hay.find(w) == std::string::npos) return false;
    return true;
}

std::vector<Movie> MovieFilter::apply(const std::vector<Movie>& all, const FilterCriteria& c) {
    std::vector<Movie> r;
    for (auto& m : all) {
        if (!c.genre.empty() && lower(m.genre) != lower(c.genre)) continue;
        if (c.yearMin && m.year < c.yearMin) continue;
        if (c.yearMax && m.year > c.yearMax) continue;
        if (c.maxDuration && m.duration > c.maxDuration) continue;
        if (m.rating < c.minRating) continue;
        if (!c.keyword.empty() && !matchesKeyword(m, c.keyword)) continue;
        r.push_back(m);
    }
    return r;
}

std::vector<std::string> MovieFilter::distinctGenres(const std::vector<Movie>& all) {
    std::set<std::string> s; for (auto& m : all) s.insert(m.genre);
    return {s.begin(), s.end()};
}
