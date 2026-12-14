#include <FireworkCloud/FireworkCloud.h>

namespace fc {

namespace {
    int ResolveVertexIdx(const std::string& in_token, std::size_t in_vertex_count) {
        std::string first = in_token.substr(0, in_token.find('/'));
        if (first.empty()) { return -1; }

        long long raw = 0;
        std::istringstream iss(first);
        if (!(iss >> raw)) { return -1; }

        long long idx = (raw > 0) ? (raw - 1)
                                  : (static_cast<long long>(in_vertex_count) + raw);
        if (idx < 0 || idx >= static_cast<long long>(in_vertex_count)) { return -1; }

        return static_cast<int>(idx);
    }
}

bool FileLoader::load(const std::string& in_path){
    this->clear();

    std::ifstream in(in_path);
    if (!in) {
        error_ = "cannot open file: " + in_path;
        return false;
    }

    std::string line;
    std::size_t line_row = 0;
    std::size_t ignored_faces_num = 0;

    while (std::getline(in, line)) {
        line_row++;
        if (!line.empty() && line.back() == '\r') { line.pop_back(); }

        std::istringstream iss(line);
        std::string tag;
        if (!(iss >> tag) || tag[0] == '#') { continue; }

        if (tag == "v") {
            Vertex p{0.0, 0.0, 0.0};
            double w = 1.0;
            if (!(iss >> p[0] >> p[1] >> p[2])) {
                error_ = "line " + std::to_string(line_row) + ": bad vertex";
                return false;
            }
            iss >> w;
            vertices_.push_back(p);
        } else if (tag == "f") {
            std::vector<int> corners;
            std::string token;
            bool failed_to_get_idx = false;
            while (iss >> token) {
                if (token[0] == '#') { break; }
                int idx = ResolveVertexIdx(token, vertices_.size());
                if (idx < 0) { failed_to_get_idx = true; break; }
                corners.push_back(idx);
            }

            if (failed_to_get_idx || corners.size() < 3) {
                ignored_faces_num++;
                continue;
            }

            for (std::size_t k = 1; k + 1 < corners.size(); k++) {
                triangles_.push_back(Triangle{corners[0], corners[k], corners[k + 1]});
            }
        }
    }

    if (vertices_.empty() || triangles_.empty()) {
        error_ = "no usable triangle data in " + in_path;
        return false;
    }

    if (ignored_faces_num > 0) {
        error_ = "ignored " + std::to_string(ignored_faces_num) + " malformed/degenerate face line(s)";
    }

    return true;
}

void FileLoader::clear() noexcept {
    vertices_.clear();
    triangles_.clear();
    error_.clear();
}

} // namespace fc

