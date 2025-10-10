#pragma once
#include <ostream>

namespace HomeEnergy
{
	typedef enum class KeyCode : uint16_t
	{
		// From glfw3.h
		Space = 32,
		Apostrophe = 39, /* ' */
		Comma = 44, /* , */
		Minus = 45, /* - */
		Period = 46, /* . */
		Slash = 47, /* / */

		D0 = 48, /* 0 */
		D1 = 49, /* 1 */
		D2 = 50, /* 2 */
		D3 = 51, /* 3 */
		D4 = 52, /* 4 */
		D5 = 53, /* 5 */
		D6 = 54, /* 6 */
		D7 = 55, /* 7 */
		D8 = 56, /* 8 */
		D9 = 57, /* 9 */

		Semicolon = 59, /* ; */
		Equal = 61, /* = */

		A = 65,
		B = 66,
		C = 67,
		D = 68,
		E = 69,
		F = 70,
		G = 71,
		H = 72,
		I = 73,
		J = 74,
		K = 75,
		L = 76,
		M = 77,
		N = 78,
		O = 79,
		P = 80,
		Q = 81,
		R = 82,
		S = 83,
		T = 84,
		U = 85,
		V = 86,
		W = 87,
		X = 88,
		Y = 89,
		Z = 90,

		LeftBracket = 91,  /* [ */
		Backslash = 92,  /* \ */
		RightBracket = 93,  /* ] */
		GraveAccent = 96,  /* ` */

		World1 = 161, /* non-US #1 */
		World2 = 162, /* non-US #2 */

		/* Function keys */
		Escape = 256,
		Enter = 257,
		Tab = 258,
		Backspace = 259,
		Insert = 260,
		Delete = 261,
		Right = 262,
		Left = 263,
		Down = 264,
		Up = 265,
		PageUp = 266,
		PageDown = 267,
		Home = 268,
		End = 269,
		CapsLock = 280,
		ScrollLock = 281,
		NumLock = 282,
		PrintScreen = 283,
		Pause = 284,
		F1 = 290,
		F2 = 291,
		F3 = 292,
		F4 = 293,
		F5 = 294,
		F6 = 295,
		F7 = 296,
		F8 = 297,
		F9 = 298,
		F10 = 299,
		F11 = 300,
		F12 = 301,
		F13 = 302,
		F14 = 303,
		F15 = 304,
		F16 = 305,
		F17 = 306,
		F18 = 307,
		F19 = 308,
		F20 = 309,
		F21 = 310,
		F22 = 311,
		F23 = 312,
		F24 = 313,
		F25 = 314,

		/* Keypad */
		KP0 = 320,
		KP1 = 321,
		KP2 = 322,
		KP3 = 323,
		KP4 = 324,
		KP5 = 325,
		KP6 = 326,
		KP7 = 327,
		KP8 = 328,
		KP9 = 329,
		KPDecimal = 330,
		KPDivide = 331,
		KPMultiply = 332,
		KPSubtract = 333,
		KPAdd = 334,
		KPEnter = 335,
		KPEqual = 336,

		LeftShift = 340,
		LeftControl = 341,
		LeftAlt = 342,
		LeftSuper = 343,
		RightShift = 344,
		RightControl = 345,
		RightAlt = 346,
		RightSuper = 347,
		Menu = 348
	} Key;

	inline std::ostream& operator<<(std::ostream& os, KeyCode keyCode)
	{
		os << static_cast<int32_t>(keyCode);
		return os;
	}
}

// From glwf3.h

/* Printable keys */
#define HENG_KEY_SPACE           ::HomeEnergy::Key::Space
#define HENG_KEY_APOSTROPHE      ::HomeEnergy::Key::Apostrophe    /* ' */
#define HENG_KEY_COMMA           ::HomeEnergy::Key::Comma         /* , */
#define HENG_KEY_MINUS           ::HomeEnergy::Key::Minus         /* - */
#define HENG_KEY_PERIOD          ::HomeEnergy::Key::Period        /* . */
#define HENG_KEY_SLASH           ::HomeEnergy::Key::Slash         /* / */
#define HENG_KEY_0               ::HomeEnergy::Key::D0
#define HENG_KEY_1               ::HomeEnergy::Key::D1
#define HENG_KEY_2               ::HomeEnergy::Key::D2
#define HENG_KEY_3               ::HomeEnergy::Key::D3
#define HENG_KEY_4               ::HomeEnergy::Key::D4
#define HENG_KEY_5               ::HomeEnergy::Key::D5
#define HENG_KEY_6               ::HomeEnergy::Key::D6
#define HENG_KEY_7               ::HomeEnergy::Key::D7
#define HENG_KEY_8               ::HomeEnergy::Key::D8
#define HENG_KEY_9               ::HomeEnergy::Key::D9
#define HENG_KEY_SEMICOLON       ::HomeEnergy::Key::Semicolon     /* ; */
#define HENG_KEY_EQUAL           ::HomeEnergy::Key::Equal         /* = */
#define HENG_KEY_A               ::HomeEnergy::Key::A
#define HENG_KEY_B               ::HomeEnergy::Key::B
#define HENG_KEY_C               ::HomeEnergy::Key::C
#define HENG_KEY_D               ::HomeEnergy::Key::D
#define HENG_KEY_E               ::HomeEnergy::Key::E
#define HENG_KEY_F               ::HomeEnergy::Key::F
#define HENG_KEY_G               ::HomeEnergy::Key::G
#define HENG_KEY_H               ::HomeEnergy::Key::H
#define HENG_KEY_I               ::HomeEnergy::Key::I
#define HENG_KEY_J               ::HomeEnergy::Key::J
#define HENG_KEY_K               ::HomeEnergy::Key::K
#define HENG_KEY_L               ::HomeEnergy::Key::L
#define HENG_KEY_M               ::HomeEnergy::Key::M
#define HENG_KEY_N               ::HomeEnergy::Key::N
#define HENG_KEY_O               ::HomeEnergy::Key::O
#define HENG_KEY_P               ::HomeEnergy::Key::P
#define HENG_KEY_Q               ::HomeEnergy::Key::Q
#define HENG_KEY_R               ::HomeEnergy::Key::R
#define HENG_KEY_S               ::HomeEnergy::Key::S
#define HENG_KEY_T               ::HomeEnergy::Key::T
#define HENG_KEY_U               ::HomeEnergy::Key::U
#define HENG_KEY_V               ::HomeEnergy::Key::V
#define HENG_KEY_W               ::HomeEnergy::Key::W
#define HENG_KEY_X               ::HomeEnergy::Key::X
#define HENG_KEY_Y               ::HomeEnergy::Key::Y
#define HENG_KEY_Z               ::HomeEnergy::Key::Z
#define HENG_KEY_LEFT_BRACKET    ::HomeEnergy::Key::LeftBracket   /* [ */
#define HENG_KEY_BACKSLASH       ::HomeEnergy::Key::Backslash     /* \ */
#define HENG_KEY_RIGHT_BRACKET   ::HomeEnergy::Key::RightBracket  /* ] */
#define HENG_KEY_GRAVE_ACCENT    ::HomeEnergy::Key::GraveAccent   /* ` */
#define HENG_KEY_WORLD_1         ::HomeEnergy::Key::World1        /* non-US #1 */
#define HENG_KEY_WORLD_2         ::HomeEnergy::Key::World2        /* non-US #2 */

/* Function keys */
#define HENG_KEY_ESCAPE          ::HomeEnergy::Key::Escape
#define HENG_KEY_ENTER           ::HomeEnergy::Key::Enter
#define HENG_KEY_TAB             ::HomeEnergy::Key::Tab
#define HENG_KEY_BACKSPACE       ::HomeEnergy::Key::Backspace
#define HENG_KEY_INSERT          ::HomeEnergy::Key::Insert
#define HENG_KEY_DELETE          ::HomeEnergy::Key::Delete
#define HENG_KEY_RIGHT           ::HomeEnergy::Key::Right
#define HENG_KEY_LEFT            ::HomeEnergy::Key::Left
#define HENG_KEY_DOWN            ::HomeEnergy::Key::Down
#define HENG_KEY_UP              ::HomeEnergy::Key::Up
#define HENG_KEY_PAGE_UP         ::HomeEnergy::Key::PageUp
#define HENG_KEY_PAGE_DOWN       ::HomeEnergy::Key::PageDown
#define HENG_KEY_HOME            ::HomeEnergy::Key::Home
#define HENG_KEY_END             ::HomeEnergy::Key::End
#define HENG_KEY_CAPS_LOCK       ::HomeEnergy::Key::CapsLock
#define HENG_KEY_SCROLL_LOCK     ::HomeEnergy::Key::ScrollLock
#define HENG_KEY_NUM_LOCK        ::HomeEnergy::Key::NumLock
#define HENG_KEY_PRINT_SCREEN    ::HomeEnergy::Key::PrintScreen
#define HENG_KEY_PAUSE           ::HomeEnergy::Key::Pause
#define HENG_KEY_F1              ::HomeEnergy::Key::F1
#define HENG_KEY_F2              ::HomeEnergy::Key::F2
#define HENG_KEY_F3              ::HomeEnergy::Key::F3
#define HENG_KEY_F4              ::HomeEnergy::Key::F4
#define HENG_KEY_F5              ::HomeEnergy::Key::F5
#define HENG_KEY_F6              ::HomeEnergy::Key::F6
#define HENG_KEY_F7              ::HomeEnergy::Key::F7
#define HENG_KEY_F8              ::HomeEnergy::Key::F8
#define HENG_KEY_F9              ::HomeEnergy::Key::F9
#define HENG_KEY_F10             ::HomeEnergy::Key::F10
#define HENG_KEY_F11             ::HomeEnergy::Key::F11
#define HENG_KEY_F12             ::HomeEnergy::Key::F12
#define HENG_KEY_F13             ::HomeEnergy::Key::F13
#define HENG_KEY_F14             ::HomeEnergy::Key::F14
#define HENG_KEY_F15             ::HomeEnergy::Key::F15
#define HENG_KEY_F16             ::HomeEnergy::Key::F16
#define HENG_KEY_F17             ::HomeEnergy::Key::F17
#define HENG_KEY_F18             ::HomeEnergy::Key::F18
#define HENG_KEY_F19             ::HomeEnergy::Key::F19
#define HENG_KEY_F20             ::HomeEnergy::Key::F20
#define HENG_KEY_F21             ::HomeEnergy::Key::F21
#define HENG_KEY_F22             ::HomeEnergy::Key::F22
#define HENG_KEY_F23             ::HomeEnergy::Key::F23
#define HENG_KEY_F24             ::HomeEnergy::Key::F24
#define HENG_KEY_F25             ::HomeEnergy::Key::F25

/* Keypad */
#define HENG_KEY_KP_0            ::HomeEnergy::Key::KP0
#define HENG_KEY_KP_1            ::HomeEnergy::Key::KP1
#define HENG_KEY_KP_2            ::HomeEnergy::Key::KP2
#define HENG_KEY_KP_3            ::HomeEnergy::Key::KP3
#define HENG_KEY_KP_4            ::HomeEnergy::Key::KP4
#define HENG_KEY_KP_5            ::HomeEnergy::Key::KP5
#define HENG_KEY_KP_6            ::HomeEnergy::Key::KP6
#define HENG_KEY_KP_7            ::HomeEnergy::Key::KP7
#define HENG_KEY_KP_8            ::HomeEnergy::Key::KP8
#define HENG_KEY_KP_9            ::HomeEnergy::Key::KP9
#define HENG_KEY_KP_DECIMAL      ::HomeEnergy::Key::KPDecimal
#define HENG_KEY_KP_DIVIDE       ::HomeEnergy::Key::KPDivide
#define HENG_KEY_KP_MULTIPLY     ::HomeEnergy::Key::KPMultiply
#define HENG_KEY_KP_SUBTRACT     ::HomeEnergy::Key::KPSubtract
#define HENG_KEY_KP_ADD          ::HomeEnergy::Key::KPAdd
#define HENG_KEY_KP_ENTER        ::HomeEnergy::Key::KPEnter
#define HENG_KEY_KP_EQUAL        ::HomeEnergy::Key::KPEqual

#define HENG_KEY_LEFT_SHIFT      ::HomeEnergy::Key::LeftShift
#define HENG_KEY_LEFT_CONTROL    ::HomeEnergy::Key::LeftControl
#define HENG_KEY_LEFT_ALT        ::HomeEnergy::Key::LeftAlt
#define HENG_KEY_LEFT_SUPER      ::HomeEnergy::Key::LeftSuper
#define HENG_KEY_RIGHT_SHIFT     ::HomeEnergy::Key::RightShift
#define HENG_KEY_RIGHT_CONTROL   ::HomeEnergy::Key::RightControl
#define HENG_KEY_RIGHT_ALT       ::HomeEnergy::Key::RightAlt
#define HENG_KEY_RIGHT_SUPER     ::HomeEnergy::Key::RightSuper
#define HENG_KEY_MENU            ::HomeEnergy::Key::Menu