#pragma once
#include "HomeEnergy.h"
#include <glad/glad.h>

namespace HomeEnergy
{
	class Texture
	{
	public:
		Texture(std::filesystem::path path);

		virtual void Bind(uint32_t slot);
		uint32_t GetRendererID() { return m_RendererID; }

		void SetRawData(const std::vector<unsigned char> data, uint32_t size);
	private:
		void LoadFromRawData(const std::vector<unsigned char> buffer, const uint32_t size);

		std::string m_Path;
		uint32_t m_Width = 0;
		uint32_t m_Height = 0;
		uint32_t m_RendererID = 0;
		GLenum m_InternalFormat = 0, m_DataFormat = 0;
		std::vector<unsigned char> m_RawData;
	};
}

