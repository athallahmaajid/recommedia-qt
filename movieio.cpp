#include "movieio.h"
#include <fstream>
#include <sstream>
#include <set>

static std::vector<std::string> split(const std::string& s, char d) {
    std::vector<std::string> r; std::string t; std::stringstream ss(s);
    while (std::getline(ss, t, d)) r.push_back(t);
    if (!s.empty() && s.back() == d) r.push_back("");
    return r;
}
static void trimLine(std::string& l) {
    while (!l.empty() && (l.back() == '\r' || l.back() == '\n')) l.pop_back();
    if (l.size() >= 3 && (unsigned char)l[0] == 0xEF) l.erase(0, 3); // BOM
}

bool MovieIO::loadMovies(const std::string& path, std::vector<Movie>& out, std::string& error) {
    std::ifstream f(path);
    if (!f) { error = "Tidak bisa membuka " + path; return false; }
    out.clear(); std::string line; int no = 0; std::set<int> ids;
    while (std::getline(f, line)) {
        ++no; trimLine(line);
        if (no == 1 || line.empty()) continue;           // lewati header
        auto c = split(line, ',');
        if (c.size() != 8) { error = "Baris " + std::to_string(no) + ": kolom harus 8"; return false; }
        try {
            Movie m;
            m.id = std::stoi(c[0]); m.title = c[1]; m.year = std::stoi(c[2]);
            m.genre = c[3]; m.duration = std::stoi(c[4]); m.rating = std::stod(c[5]);
            m.director = c[6]; m.tags = split(c[7], ';');
            if (!ids.insert(m.id).second) { error = "ID ganda di baris " + std::to_string(no); return false; }
            out.push_back(m);
        } catch (...) { error = "Baris " + std::to_string(no) + ": angka tidak valid"; return false; }
    }
    if (out.empty()) { error = "Dataset kosong"; return false; }
    return true;
}

bool MovieIO::loadRelations(const std::string& path, const std::vector<Movie>& movies,
                            std::vector<Relation>& out, std::string& error) {
    std::ifstream f(path);
    if (!f) { error = "Tidak bisa membuka " + path; return false; }
    std::set<int> ids; for (auto& m : movies) ids.insert(m.id);
    out.clear(); std::string line; int no = 0;
    while (std::getline(f, line)) {
        ++no; trimLine(line);
        if (no == 1 || line.empty()) continue;
        auto c = split(line, ',');
        if (c.size() < 3) { error = "Relasi baris " + std::to_string(no) + " tidak valid"; return false; }
        try {
            Relation r; r.a = std::stoi(c[0]); r.b = std::stoi(c[1]); r.weight = std::stoi(c[2]);
            r.reason = c.size() > 3 ? c[3] : "";
            if (!ids.count(r.a) || !ids.count(r.b) || r.a == r.b) {
                error = "Relasi baris " + std::to_string(no) + ": id tidak dikenal"; return false; }
            out.push_back(r);
        } catch (...) { error = "Relasi baris " + std::to_string(no) + ": angka tidak valid"; return false; }
    }
    return true;
}

std::vector<std::vector<std::pair<int,int>>> MovieIO::buildAdjacency(
    const std::vector<Relation>& rel, int maxId) {
    std::vector<std::vector<std::pair<int,int>>> adj(maxId + 1);
    for (auto& r : rel) { adj[r.a].push_back({r.b, r.weight}); adj[r.b].push_back({r.a, r.weight}); }
    return adj;
}
