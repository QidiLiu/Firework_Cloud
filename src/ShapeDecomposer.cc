#include <FireworkCloud/ShapeDecomposer.h>

#include <CoACD/coacd.h>

#include <cmath>
#include <exception>
#include <string>
#include <utility>

namespace fc {

namespace {

std::string ToString(PreprocessMode in_mode) {
    switch (in_mode) {
        case PreprocessMode::Auto: return "auto";
        case PreprocessMode::On: return "on";
        case PreprocessMode::Off: return "off";
    }
    return "auto";
}

std::string ToString(ApproximationMode in_mode) {
    switch (in_mode) {
        case ApproximationMode::ConvexHull: return "ch";
        case ApproximationMode::Box: return "box";
    }
    return "ch";
}

bool ValidateParams(const DecompositionParams& in_params, std::string& out_error) {
    if (!std::isfinite(in_params.threshold) || in_params.threshold <= 0.0) {
        out_error = "decomposition threshold must be a positive finite number";
        return false;
    }
    if (!in_params.real_metric && in_params.threshold > 1.0) {
        out_error = "normalized decomposition threshold must be in (0, 1]";
        return false;
    }
    if (in_params.max_convex_hulls != -1 && in_params.max_convex_hulls <= 0) {
        out_error = "max_convex_hulls must be -1 or a positive integer";
        return false;
    }
    if (in_params.prep_resolution < 5 || in_params.prep_resolution > 1000) {
        out_error = "prep_resolution must be in [5, 1000]";
        return false;
    }
    if (in_params.sample_resolution <= 0) {
        out_error = "sample_resolution must be positive";
        return false;
    }
    if (in_params.mcts_nodes <= 0 || in_params.mcts_iterations <= 0 ||
        in_params.mcts_max_depth <= 0) {
        out_error = "MCTS parameters must be positive";
        return false;
    }
    if (in_params.decimate && in_params.max_convex_hull_vertices <= 0) {
        out_error = "max_convex_hull_vertices must be positive when decimate is enabled";
        return false;
    }
    if (in_params.extrude &&
        (!std::isfinite(in_params.extrude_margin) || in_params.extrude_margin < 0.0)) {
        out_error = "extrude_margin must be non-negative and finite";
        return false;
    }
    return true;
}

bool ValidateMesh(const Mesh& in_mesh, std::string& out_error) {
    if (in_mesh.vertices.empty()) {
        out_error = "input mesh has no vertices";
        return false;
    }
    if (in_mesh.triangles.empty()) {
        out_error = "input mesh has no triangles";
        return false;
    }

    for (std::size_t i = 0; i < in_mesh.vertices.size(); ++i) {
        const Vertex& v = in_mesh.vertices[i];
        if (!std::isfinite(v[0]) || !std::isfinite(v[1]) || !std::isfinite(v[2])) {
            out_error = "input mesh contains a non-finite vertex at index " +
                        std::to_string(i);
            return false;
        }
    }

    const long long vertex_count =
        static_cast<long long>(in_mesh.vertices.size());

    for (std::size_t i = 0; i < in_mesh.triangles.size(); ++i) {
        const Triangle& tri = in_mesh.triangles[i];
        for (int corner : tri) {
            if (corner < 0 ||
                static_cast<long long>(corner) >= vertex_count) {
                out_error = "input triangle " + std::to_string(i) +
                            " has an out-of-range vertex index";
                return false;
            }
        }
        if (tri[0] == tri[1] || tri[1] == tri[2] || tri[2] == tri[0]) {
            out_error = "input triangle " + std::to_string(i) +
                        " has duplicate vertex indices";
            return false;
        }
    }

    return true;
}

} // namespace

ShapeDecomposer::ShapeDecomposer(const DecompositionParams& in_params)
    : params_(in_params) {}

void ShapeDecomposer::clear() noexcept {
    error_.clear();
}

bool ShapeDecomposer::decompose(const Mesh& in_mesh,
                                std::vector<Mesh>& out_components) {
    clear();
    out_components.clear();

    if (!ValidateParams(params_, error_)) {
        return false;
    }
    if (!ValidateMesh(in_mesh, error_)) {
        return false;
    }

    coacd::Mesh input;
    input.vertices = in_mesh.vertices;
    input.indices = in_mesh.triangles;

    try {
        std::vector<coacd::Mesh> hulls = coacd::CoACD(
            input,
            params_.threshold,
            params_.max_convex_hulls,
            ToString(params_.preprocess_mode),
            params_.prep_resolution,
            params_.sample_resolution,
            params_.mcts_nodes,
            params_.mcts_iterations,
            params_.mcts_max_depth,
            params_.pca,
            params_.merge,
            params_.decimate,
            params_.max_convex_hull_vertices,
            params_.extrude,
            params_.extrude_margin,
            ToString(params_.approximation_mode),
            params_.seed,
            params_.real_metric);

        if (hulls.empty()) {
            error_ = "CoACD returned no convex components";
            return false;
        }

        out_components.reserve(hulls.size());

        for (const coacd::Mesh& hull : hulls) {
            if (hull.vertices.empty() || hull.indices.empty()) {
                out_components.clear();
                error_ = "CoACD returned an empty convex component";
                return false;
            }

            Mesh component;
            component.vertices = hull.vertices;
            component.triangles = hull.indices;
            out_components.push_back(std::move(component));
        }

        return true;
    } catch (const std::exception& e) {
        out_components.clear();
        error_ = std::string("CoACD decomposition failed: ") + e.what();
        return false;
    } catch (...) {
        out_components.clear();
        error_ = "CoACD decomposition failed: unknown error";
        return false;
    }
}

} // namespace fc
