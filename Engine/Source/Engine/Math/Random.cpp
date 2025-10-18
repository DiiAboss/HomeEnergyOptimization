#include "Random.h"

#include "Random.h"

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/matrix_decompose.hpp>
#include <random>

namespace HomeEnergy::Random
{
	float GetRandomFloat(float start, float end)
	{
		static std::random_device rd;
		static std::mt19937 gen(rd());
		std::uniform_real_distribution<float> dist(start, end);
		return dist(gen);
	}

	int GetRandomInt(int start, int end)
	{
		static std::random_device rd;
		static std::mt19937 gen(rd());
		std::uniform_int_distribution<> dist(start, end);
		return dist(gen);
	}
}