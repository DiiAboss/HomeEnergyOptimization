#pragma once
#include "fmod.h"
#include "fmod.hpp"

#include <glm/glm.hpp>

namespace HomeEnergy
{
	class SoundDevice
	{
	public:
		SoundDevice();
		~SoundDevice();

		void Update();

		void SetListenerPosition(glm::vec3 position, glm::vec3 forward);

		FMOD::System* GetSoundSystem() { return m_SoundSystem; }

		inline static SoundDevice& Get() { return *s_Instance; }

	private:
		FMOD::System* m_SoundSystem;
		void* m_ExtraDriverData = 0;

		FMOD_VECTOR m_LastPos;

		inline static SoundDevice* s_Instance;
	};
}

