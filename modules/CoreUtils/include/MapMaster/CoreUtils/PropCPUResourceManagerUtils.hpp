# pragma once

# include <concepts>
# include <cstdio>
# include <memory>

# include <assimp/Importer.hpp>
# include <assimp/scene.h>

# include <stb_image.h>

namespace MapMaster::CoreUtils {

namespace PropCPUResourceManagerUtils {

struct DummyTexture;

struct Texture {
	// NOLINTBEGIN(cppcoreguidelines-avoid-const-or-ref-data-members)
	const int width;
	const int height;
	const int channels;
	const std::shared_ptr <unsigned char> pixels;
	// NOLINTEND(cppcoreguidelines-avoid-const-or-ref-data-members)

	using Dummy = DummyTexture;

	Texture (int width, int height, int channels, unsigned char * pixels)
		: width (width), height (height), channels (channels), pixels (pixels)
	{}

	Texture (int width, int height, int channels, unsigned char * pixels, std::invocable <unsigned char *> auto deleter)
		: width (width), height (height), channels (channels), pixels (pixels, deleter)
	{}

	static Texture FromSTBI (int width, int height, int channels, unsigned char * pixels) {
		return {width, height, channels, pixels, stbi_image_free};
	}

	static Texture FromFileHandles (std::FILE * && diffuseFileHandle, std::FILE * && alphaFileHandle);
};

struct DummyTexture : Texture {
	DummyTexture ()
		// NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers)
		: Texture (1, 1, 4, new unsigned char [4] {0x80, 0x00, 0x00, 0x80})
	{}
};

struct DummyMesh {
	std::shared_ptr <Assimp::Importer> importer;
	const aiScene * scene = nullptr;

	DummyMesh (int assimpPostProcessorSteps, unsigned int assimpImporterRemoveComponentFlags);
};

} // namespace PropCPUResourceManagerUtils

} // namespace MapMaster::CoreUtils
