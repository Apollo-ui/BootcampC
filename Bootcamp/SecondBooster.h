#pragma once
#include "Booster.h"

namespace GameProject::CoreGame
{
	class SecondBooster : public Booster
	{
	public:
		SecondBooster(const std::string name);

		std::string GetType() const override;
	};
}
