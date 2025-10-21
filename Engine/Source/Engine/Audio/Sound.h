#pragma once
#include "fmod.h"
#include "fmod.hpp"

#include <vector>

namespace HomeEnergy
{
	class Sound
	{
	public:
		Sound(const char* fileName);
		~Sound();

		FMOD::Sound* GetSound() { return m_Sound; }
	private:
		FMOD::Sound* m_Sound;

		std::vector<unsigned char> m_RawData;
	};
}

