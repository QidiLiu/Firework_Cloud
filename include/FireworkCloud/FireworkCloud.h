#pragma once

#include <FireworkCloud/Mesh.h>

#include <array>
#include <cstddef>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace fc {

class FileLoader {
public:
    
    using Vertex = fc::Vertex;
    using Triangle = fc::Triangle;

    FileLoader() = default;

    explicit FileLoader(const std::string& init_path) {
        if (!load(init_path)) { throw std::runtime_error(error_); }
    }

    Mesh mesh() const {
        Mesh result;
        result.vertices = vertices_;
        result.triangles = triangles_;
        return result;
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
