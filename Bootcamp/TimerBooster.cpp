#include "TimerBooster.h"
#include <Core/Log.h>

namespace GameProject::CoreGame
{
	TimerBooster::TimerBooster(const std::string name)
		: Booster(name),
		_duration(0.0f)
	{
		LOG_INFO("TimerBooster под названием " << GetName() << " создан.");
	}

	TimerBooster::TimerBooster(const std::string name, const float duration)
		: Booster(name),
		_duration(duration)
	{
		LOG_INFO("TimerBooster под названием " << GetName() << " и с длительностью " << GetDuration() << " создан.");
	}

	TimerBooster::~TimerBooster()
	{
		LOG_INFO("TimerBooster под названием " << GetName() << " удален.");
	}

	void TimerBooster::SetDuration(const float duration)
	{
		_duration = duration;
	}

	float TimerBooster::GetDuration()
	{
		return _duration;
	}

	void TimerBooster::Use()
	{
		LOG_INFO("TimerBooster под названием " << GetName() << " и с длительностью " << GetDuration() << " использован.");
	}

	std::string TimerBooster::GetType() const
	{
		return "TimerBooster";
	}
}
