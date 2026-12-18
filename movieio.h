#pragma once
#include "movie.h"
#include <string>
#include <vector>

namespace MovieIO {
// Return false jika file tidak bisa dibuka / format salah; pesan di `error`.
bool loadMovies(const std::string& path, std::vector<Movie>& out, std::string& error);
bool loadRelations(const std::string& path, const std::vector<Movie>& movies,
                   std::vector<Relation>& out, std::string& error);
// Adjacency list: adj[id] = daftar (id_tetangga, weight). Siap dipakai modul Graph.
std::vector<std::vector<std::pair<int,int>>> buildAdjacency(
    const std::vector<Relation>& rel, int maxId);
}
