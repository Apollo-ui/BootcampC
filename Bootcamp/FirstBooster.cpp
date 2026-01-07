#include "FirstBooster.h"

namespace GameProject::CoreGame
{
	FirstBooster::FirstBooster(const std::string name)
		: Booster(name)
	{
		LOG_INFO("FirstBooster под названием " << GetName() << " создан.");
	}

	std::string FirstBooster::GetType() const
	{
		return "FirstBooster";
	}
}
