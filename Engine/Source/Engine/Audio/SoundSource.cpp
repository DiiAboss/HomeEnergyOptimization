#include "SoundSource.h"
#include "SoundDevice.h"

namespace HomeEnergy
{
	SoundSource::SoundSource()
	{
	}

	SoundSource::~SoundSource()
	{
	}

	void SoundSource::Play(glm::vec3 audioPosition)
	{
		if (m_Sound)
		{
			// Set data
			if (m_Loop)
				m_Sound->setMode(FMOD_LOOP_NORMAL);
			else
				m_Sound->setMode(FMOD_LOOP_OFF);

			if (m_Is3D)
				m_Sound->setMode(FMOD_3D);
			else
				m_Sound->setMode(FMOD_2D);

			FMOD_VECTOR pos = { audioPosition.x, audioPosition.y, audioPosition.z };
			FMOD_VECTOR vel = { 0.0f, 0.0f, 0.0f };

			SoundDevice::Get().GetSoundSystem()->playSound(m_Sound, 0, false, &m_Channel);
			m_Channel->set3DAttributes(&pos, &vel);
			m_Channel->setVolume(m_Volume);
			if (m_Mute)
				m_Channel->setVolume(0.0f);

			m_Channel->setPitch(m_Pitch);
		}
	}

	void SoundSource::SetSound(FMOD::Sound* sound)
	{
		m_Sound = sound;
	}

	void SoundSource::SetVolume(float volume)
	{
		m_Volume = volume;

		if (m_Channel)
			m_Channel->setVolume(m_Volume);
	}
}