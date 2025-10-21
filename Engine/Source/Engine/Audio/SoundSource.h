#pragma once
#include "fmod.h"
#include "fmod.hpp"

#include <glm/glm.hpp>

namespace HomeEnergy
{
	class SoundSource
	{
	public:
		SoundSource();
		~SoundSource();

		void Play(glm::vec3 audioPosition);

		void SetSound(FMOD::Sound* sound);

		void SetVolume(float volume);

		float GetVolume() { return m_Volume; }

	private:
		FMOD::Sound* m_Sound;
		FMOD::Channel* m_Channel = 0;

		float m_Pitch = 1.0f;
		float m_Volume = 1.0f;
		float m_Position[3] = { 0,0,0 };
		float m_Velocity[3] = { 0,0,0 };
		bool m_Loop = false;
		bool m_Mute = false;
		bool m_Is3D = false;
	};
}

