#include "Booster.h"
#include <Core/Log.h>

namespace GameProject::CoreGame
{
	Booster::Booster()
	{
		LOG_INFO("Booster создан.");
	}

	Booster::Booster(const std::string name)
		: _name(name)
	{
		LOG_INFO("Booster под названием " << _name << " создан.");
	}

	Booster::~Booster()
	{
		LOG_INFO("Booster под названием " << _name << " удален.");
	}

	std::string Booster::GetName()
	{
		return _name;
	}

	void Booster::SetName(const std::string name)
	{
		_name = name;
	}

	void Booster::Use()
	{
		LOG_INFO("Booster с именем " << GetName() << " использован.");
	}

	std::string Booster::GetType() const
	{
		return "Booster";
	}
}
