#pragma once

#include <array>
#include <vector>

namespace fc {

using Vertex = std::array<double, 3>;
using Triangle = std::array<int, 3>;

struct Mesh {
    std::vector<Vertex> vertices;
    std::vector<Triangle> triangles;

    bool empty() const noexcept {
        return vertices.empty() || triangles.empty();
    }
};

} // namespace fc
