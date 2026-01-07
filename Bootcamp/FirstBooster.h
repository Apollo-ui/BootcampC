#pragma once
#include "Booster.h"

namespace GameProject::CoreGame
{
	class FirstBooster : public Booster
	{
	public:
		FirstBooster(const std::string name);

		std::string GetType() const override;
	};
}
