#pragma once
#include "Booster.h"

namespace GameProject::CoreGame
{
	class TimerBooster : public Booster
	{
	private:
		float _duration;

	public:
		TimerBooster(const std::string name);
		TimerBooster(const std::string name, const float duration);
		~TimerBooster();

		void SetDuration(const float duration);
		float GetDuration();
		void Use();
		std::string GetType() const override;
	};
}
