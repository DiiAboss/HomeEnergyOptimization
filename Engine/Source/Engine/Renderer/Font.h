#pragma once
#include "HomeEnergy.h"
#include <filesystem>
#include <vector>

#include "Engine/Renderer/Texture.h"

#undef INFINITE
#include "msdf-atlas-gen.h"

namespace HomeEnergy
{
	struct MSDFData
	{
		std::vector<msdf_atlas::GlyphGeometry> Glyphs;
		msdf_atlas::FontGeometry FontGeometry;
	};

	class Font
	{
	public:
		Font(std::filesystem::path path);

		MSDFData* GetMSDFData() const { return m_Data; }
		Ref<Texture> GetAtlasTexture() const { return m_AtlasTexture; }

	private:
		MSDFData* m_Data = nullptr;
		Ref<Texture> m_AtlasTexture;

		std::vector<unsigned char> m_RawData;
	};
}

