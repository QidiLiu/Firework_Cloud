#include <FireworkCloud/FireworkCloud.h>
#include <FireworkCloud/ShapeDecomposer.h>

#include <gtest/gtest.h>

#include <string>
#include <vector>

namespace {

std::string AssetPath(const std::string& name) {
    return std::string(FC_TEST_ASSET_DIR) + "/" + name;
}

fc::Mesh LoadAssetMesh(const std::string& name) {
    fc::FileLoader loader;
    EXPECT_TRUE(loader.load(AssetPath(name))) << loader.error();
    return loader.mesh();
}

void ExpectValidMesh(const fc::Mesh& mesh) {
    EXPECT_FALSE(mesh.vertices.empty());
    EXPECT_FALSE(mesh.triangles.empty());

    const int vertex_count = static_cast<int>(mesh.vertices.size());
    for (const fc::Triangle& tri : mesh.triangles) {
        EXPECT_GE(tri[0], 0);
        EXPECT_LT(tri[0], vertex_count);
        EXPECT_GE(tri[1], 0);
        EXPECT_LT(tri[1], vertex_count);
        EXPECT_GE(tri[2], 0);
        EXPECT_LT(tri[2], vertex_count);
    }
}

}  // namespace

TEST(ShapeDecomposerTest, DecomposesCubeIntoOneComponent) {
    const fc::Mesh input = LoadAssetMesh("sample_0.obj");

    fc::DecompositionParams params;
    params.seed = 0;

    fc::ShapeDecomposer decomposer(params);
    std::vector<fc::Mesh> components;

    ASSERT_TRUE(decomposer.decompose(input, components)) << decomposer.error();
    ASSERT_EQ(components.size(), 1u);
    ExpectValidMesh(components[0]);
}

TEST(ShapeDecomposerTest, DecomposesConcaveLShapeIntoMultipleComponents) {
    const fc::Mesh input = LoadAssetMesh("l_shape.obj");

    fc::DecompositionParams params;
    params.threshold = 0.05;
    params.seed = 0;

    fc::ShapeDecomposer decomposer(params);
    std::vector<fc::Mesh> components;

    ASSERT_TRUE(decomposer.decompose(input, components)) << decomposer.error();
    EXPECT_GE(components.size(), 2u);

    for (const fc::Mesh& component : components) {
        ExpectValidMesh(component);
    }
}

TEST(ShapeDecomposerTest, RejectsEmptyMesh) {
    fc::Mesh empty;
    fc::ShapeDecomposer decomposer;
    std::vector<fc::Mesh> components;

    EXPECT_FALSE(decomposer.decompose(empty, components));
    EXPECT_FALSE(decomposer.error().empty());
    EXPECT_TRUE(components.empty());
}

TEST(ShapeDecomposerTest, RejectsOutOfRangeTriangleIndex) {
    fc::Mesh invalid;
    invalid.vertices = {{{0.0, 0.0, 0.0},
                         {1.0, 0.0, 0.0},
                         {0.0, 1.0, 0.0}}};
    invalid.triangles = {{{0, 1, 3}}};

    fc::ShapeDecomposer decomposer;
    std::vector<fc::Mesh> components;

    EXPECT_FALSE(decomposer.decompose(invalid, components));
    EXPECT_FALSE(decomposer.error().empty());
    EXPECT_TRUE(components.empty());
}

TEST(ShapeDecomposerTest, RejectsDegenerateTriangle) {
    fc::Mesh invalid;
    invalid.vertices = {{{0.0, 0.0, 0.0},
                         {1.0, 0.0, 0.0},
                         {0.0, 1.0, 0.0}}};
    invalid.triangles = {{{0, 1, 1}}};

    fc::ShapeDecomposer decomposer;
    std::vector<fc::Mesh> components;

    EXPECT_FALSE(decomposer.decompose(invalid, components));
    EXPECT_FALSE(decomposer.error().empty());
    EXPECT_TRUE(components.empty());
}
