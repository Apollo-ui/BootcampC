#include "SecondBooster.h"

namespace GameProject::CoreGame
{
	SecondBooster::SecondBooster(const std::string name)
		: Booster(name)
	{
		LOG_INFO("SecondBooster под названием " << GetName() << " создан.");
	}

	std::string SecondBooster::GetType() const
	{
		return "SecondBooster";
	}
}
