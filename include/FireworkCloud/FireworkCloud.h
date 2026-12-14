#pragma once

#include <array>
#include <vector>
#include <fstream>
#include <sstream>

namespace fc {

class FileLoader {
public:
    
    using Vertex = std::array<double, 3>;
    using Triangle = std::array<int, 3>;

    FileLoader() = default;

    explicit FileLoader(const std::string& init_path) {
        if (!load(init_path)) { throw std::runtime_error(error_); }
    }

    bool load(const std::string& in_path);

    const std::vector<Vertex>& vertices() const noexcept { return vertices_; }
    const std::vector<Triangle>& triangles() const noexcept { return triangles_; }
    const std::string& error() const noexcept { return error_; }
    std::size_t GetVertexCount() const noexcept { return vertices_.size(); }
    std::size_t GetTriangleCount() const noexcept { return triangles_.size(); }

    void clear() noexcept;

private:
    
    std::vector<Vertex> vertices_;
    std::vector<Triangle> triangles_;
    std::string error_;
};

} // namespace fc

