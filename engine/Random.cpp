#include <random>
#include <ctime>

namespace Random
{
#ifndef BECKETT_RANDOMIZER
#define BECKETT_RANDOMIZER 1
#endif
#if BECKETT_RANDOMIZER == 2
	//Better but bigger
	using rndEngine = std::mt19937;
#elif BECKETT_RANDOMIZER == 1
	//Still good but smaller
	using rndEngine = std::ranlux24_base;
#else
	//Crap but smallest
	using rndEngine = std::minstd_rand0;
#endif

	static rndEngine engine((unsigned int)std::clock());

	auto size = sizeof(engine);

	void Seed(unsigned int newSeed)
	{
		engine.seed(newSeed);
	}

	void Seed()
	{
		auto newSeed = (unsigned int)std::clock();
		engine.seed(newSeed);
	}

	int GetInt(int min, int max)
	{
		std::uniform_int_distribution<> dist(min, max - 1);
		return dist(engine);
	}

	int GetInt(int max)
	{
		return GetInt(0, max);
	}

	int GetInt()
	{
		return GetInt(0, RAND_MAX);
	}

	float GetFloat(float min, float max)
	{
		std::uniform_real_distribution<> dist(min, max);
		return (float)dist(engine);
	}

	float GetFloat(float max)
	{
		return GetFloat(0.0f, max);
	}

	float GetFloat()
	{
		return GetFloat(0.0f, 1.0f);
	}

	bool Flip()
	{
		return GetFloat() > 0.5f;
	}
}
