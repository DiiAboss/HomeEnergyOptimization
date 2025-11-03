#include "SoundDevice.h"
#include "Engine/Core/Debug.h"

const int   INTERFACE_UPDATETIME = 50;
const float DISTANCEFACTOR = 1.0f;

namespace HomeEnergy
{
	SoundDevice::SoundDevice()
	{
		s_Instance = this;
		FMOD_RESULT result;

		result = FMOD::System_Create(&m_SoundSystem);
		if (result != FMOD_OK)
		{
			Debug::Log(LogType::Error, "Failed to create fmod sound system");
		}

		result = m_SoundSystem->init(32, FMOD_INIT_NORMAL, m_ExtraDriverData);
		if (result != FMOD_OK)
		{
			Debug::Log(LogType::Error, "Failed to initialize fmod sound system");
		}

		m_SoundSystem->set3DSettings(1.0, DISTANCEFACTOR, 1.0f);
	}

	SoundDevice::~SoundDevice()
	{

	}

	void SoundDevice::Update()
	{
		if (m_SoundSystem)
			m_SoundSystem->update();
	}

	void SoundDevice::SetListenerPosition(glm::vec3 position, glm::vec3 forward)
	{
		FMOD_VECTOR listenerpos = { position.x, position.y, position.z };
		FMOD_VECTOR fmodForward = { forward.x, forward.y, forward.z };
		FMOD_VECTOR vel;
		FMOD_VECTOR up = { 0.0f, 1.0f, 0.0f };
		vel.x = (listenerpos.x - m_LastPos.x) * (1000 / INTERFACE_UPDATETIME);
		vel.y = (listenerpos.y - m_LastPos.y) * (1000 / INTERFACE_UPDATETIME);
		vel.z = (listenerpos.z - m_LastPos.z) * (1000 / INTERFACE_UPDATETIME);

		// store pos for next time
		m_LastPos = listenerpos;

		m_SoundSystem->set3DListenerAttributes(0, &listenerpos, &vel, &fmodForward, &up);
	}
}