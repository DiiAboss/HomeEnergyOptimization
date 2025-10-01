#pragma once

#include <memory>
#include <stdlib.h>
#include <iostream>

namespace HomeEnergy
{
	template<typename T>
	using Scope = std::unique_ptr<T>;
	template<typename T, typename ... Args>
	constexpr Scope<T> CreateScope(Args&& ... args)
	{
		return std::make_unique<T>(std::forward<Args>(args)...);
	}

	template<typename T>
	using Ref = std::shared_ptr<T>;
	template<typename T, typename ... Args>
	constexpr Ref<T> CreateRef(Args&& ... args)
	{
		try
		{
			auto ptr = std::make_shared<T>(std::forward<Args>(args)...);
			return ptr;
		}
		catch (const std::bad_alloc& e)
		{
			std::cout << "Memory allocation failed: " << e.what() << std::endl;
		}

		return nullptr;
	}
}