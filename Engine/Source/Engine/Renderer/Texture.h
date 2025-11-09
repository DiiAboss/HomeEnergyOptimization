#pragma once
#include "HomeEnergy.h"
#include <glad/glad.h>

namespace HomeEnergy
{
	enum class ImageFormat
	{
		None = 0,
		R8,
		RGB8,
		RGBA8,
		RGBA32F
	};

	struct TextureSpecification
	{
		uint32_t Width = 1;
		uint32_t Height = 1;
		ImageFormat Format = ImageFormat::RGBA8;
		bool GenerateMips = true;
	};

	class Texture
	{
	public:
		Texture(std::filesystem::path path);
		Texture(const TextureSpecification& specification);

		virtual const TextureSpecification& GetSpecification() const { return m_Specification; }

		virtual uint32_t GetWidth() const;
		virtual uint32_t GetHeight() const;

		virtual void Bind(uint32_t slot);
		uint32_t GetRendererID() { return m_RendererID; }

		virtual void SetData(void* data, uint32_t size);
		void SetRawData(const std::vector<unsigned char> data, uint32_t size);
	private:
		void LoadFromRawData(const std::vector<unsigned char> buffer, const uint32_t size);

		TextureSpecification m_Specification;

		std::string m_Path;
		uint32_t m_Width = 0;
		uint32_t m_Height = 0;
		uint32_t m_RendererID = 0;
		GLenum m_InternalFormat = 0, m_DataFormat = 0;
		std::vector<unsigned char> m_RawData;
	};
}

