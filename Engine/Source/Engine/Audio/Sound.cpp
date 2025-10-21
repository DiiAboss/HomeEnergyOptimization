#include "Sound.h"
#include "HomeEnergy.h"
#include "SoundDevice.h"

namespace HomeEnergy
{
	Sound::Sound(const char* fileName)
	{
		// Store raw data
		{
			std::ifstream file(fileName, std::ios::binary);
			if (!file.is_open())
			{
				std::string filenameStr = fileName;
				Debug::Log(LogType::Error, "Error: Unable to open file " + filenameStr);
				return;
			}

			// Read all data into the vector
			file.seekg(0, std::ios::end);
			std::streamsize fileSize = file.tellg();
			file.seekg(0, std::ios::beg);

			m_RawData.resize(fileSize);
			file.read(reinterpret_cast<char*>(m_RawData.data()), fileSize);

		}

		SoundDevice::Get().GetSoundSystem()->createSound(fileName, FMOD_DEFAULT, 0, &m_Sound);

		m_Sound->set3DMinMaxDistance(0.5f * 1.0f, 5.0f * 1.0f);
	}

	Sound::~Sound()
	{

	}
}