#include "movieio.h"
#include "moviefilter.h"
#include <iostream>
int main() {
    std::vector<Movie> movies; std::vector<Relation> rel; std::string err;
    if (!MovieIO::loadMovies("data/movies.csv", movies, err)) { std::cerr << err << "\n"; return 1; }
    if (!MovieIO::loadRelations("data/relations.csv", movies, rel, err)) { std::cerr << err << "\n"; return 1; }
    std::cout << movies.size() << " film, " << rel.size() << " relasi\n";
    FilterCriteria c; c.genre = "Crime"; std::cout << "Crime: " << MovieFilter::apply(movies, c).size() << "\n";
    c = {}; c.keyword = "nolan twist"; for (auto& m : MovieFilter::apply(movies, c)) std::cout << " - " << m.title << "\n";
    c = {}; c.yearMin = 2015; c.maxDuration = 130; c.minRating = 8.0;
    std::cout << "2015+, <=130m, rating>=8: " << MovieFilter::apply(movies, c).size() << "\n";
    auto adj = MovieIO::buildAdjacency(rel, 30);
    for (int i = 1; i <= 30; ++i) if (adj[i].empty()) std::cout << "Node terisolasi: " << i << "\n";
}
