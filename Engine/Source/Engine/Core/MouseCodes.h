#pragma once
#include <ostream>

namespace HomeEnergy
{
	typedef enum class MouseCode : uint16_t
	{
		Button0 = 0,
		Button1 = 1,
		Button2 = 2,
		Button3 = 3,
		Button4 = 4,
		Button5 = 5,
		Left = Button0,
		Right = Button1,
		Middle = Button2
	} Mouse;

	enum class CursorMode
	{
		Normal = 0,
		Hidden = 1,
		Locked = 2
	};

	inline std::ostream& operator<<(std::ostream& os, MouseCode button)
	{
		os << static_cast<int32_t>(button);
		return os;
	}
}

#define HENG_MOUSE_BUTTON_0      ::HomeEnergy::Mouse::Button0
#define HENG_MOUSE_BUTTON_1      ::HomeEnergy::Mouse::Button1
#define HENG_MOUSE_BUTTON_2      ::HomeEnergy::Mouse::Button2
#define HENG_MOUSE_BUTTON_3      ::HomeEnergy::Mouse::Button3
#define HENG_MOUSE_BUTTON_4      ::HomeEnergy::Mouse::Button4
#define HENG_MOUSE_BUTTON_5      ::HomeEnergy::Mouse::Button5
#define HENG_MOUSE_BUTTON_6      ::HomeEnergy::Mouse::Button6
#define HENG_MOUSE_BUTTON_7      ::HomeEnergy::Mouse::Button7
#define HENG_MOUSE_BUTTON_LAST   ::HomeEnergy::Mouse::ButtonLast
#define HENG_MOUSE_BUTTON_LEFT   ::HomeEnergy::Mouse::ButtonLeft
#define HENG_MOUSE_BUTTON_RIGHT  ::HomeEnergy::Mouse::ButtonRight
#define HENG_MOUSE_BUTTON_MIDDLE ::HomeEnergy::Mouse::ButtonMiddle