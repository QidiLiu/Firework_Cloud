#pragma once

#include <FireworkCloud/Mesh.h>

#include <string>
#include <vector>

namespace fc {

enum class PreprocessMode {
    Auto,
    On,
    Off
};

enum class ApproximationMode {
    ConvexHull,
    Box
};

struct DecompositionParams {
    double threshold = 0.05;
    int max_convex_hulls = -1;
    PreprocessMode preprocess_mode = PreprocessMode::Auto;
    int prep_resolution = 50;
    int sample_resolution = 2000;
    int mcts_nodes = 20;
    int mcts_iterations = 150;
    int mcts_max_depth = 3;
    bool pca = false;
    bool merge = true;
    bool decimate = false;
    int max_convex_hull_vertices = 256;
    bool extrude = false;
    double extrude_margin = 0.01;
    ApproximationMode approximation_mode = ApproximationMode::ConvexHull;
    unsigned int seed = 0;
    bool real_metric = false;
};

class ShapeDecomposer {
public:
    explicit ShapeDecomposer(
        const DecompositionParams& in_params = DecompositionParams());

    bool decompose(const Mesh& in_mesh, std::vector<Mesh>& out_components);

    const std::string& error() const noexcept { return error_; }
    void clear() noexcept;

private:
    DecompositionParams params_;
    std::string error_;
};

} // namespace fc
