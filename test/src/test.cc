#include <FireworkCloud/FireworkCloud.h>

#include <gtest/gtest.h>

#include <stdexcept>
#include <string>

namespace {

std::string AssetPath(const std::string& name) {
    return std::string(FC_TEST_ASSET_DIR) + "/" + name;
}

}  // namespace

TEST(FileLoaderTest, LoadsSampleCube) {
    fc::FileLoader loader;
    ASSERT_TRUE(loader.load(AssetPath("sample_0.obj"))) << loader.error();

    EXPECT_EQ(loader.GetVertexCount(), 8u);
    EXPECT_EQ(loader.GetTriangleCount(), 12u);  // 6 quads -> 2 triangles each
}

TEST(FileLoaderTest, ResolvesNegativeVertexIndices) {
    fc::FileLoader loader;
    ASSERT_TRUE(loader.load(AssetPath("sample_0.obj"))) << loader.error();

    // Third face is "f -8 -4 -3 -7" -> (0,4,5), (0,5,1).
    ASSERT_GT(loader.GetTriangleCount(), 4u);
    const fc::FileLoader::Triangle expected{0, 4, 5};
    EXPECT_EQ(loader.triangles()[4], expected);
}

TEST(FileLoaderTest, FailsOnMissingFile) {
    fc::FileLoader loader;

    EXPECT_FALSE(loader.load(AssetPath("missing_0.obj")));
    EXPECT_FALSE(loader.error().empty());
}

TEST(FileLoaderTest, ConstructorThrowsOnFailure) {
    EXPECT_THROW(fc::FileLoader(AssetPath("missing_0.obj")), std::runtime_error);
}
