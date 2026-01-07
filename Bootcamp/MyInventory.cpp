//◦ Playrix ◦
#include "MyInventory.h"

namespace GameProject::CoreGame
{
	int MyInventory::overallBoosterCount = 0;

	MyInventory::MyInventory()
		: _maxCount(5)
	{
		LOG_INFO("MyInventory создан. Максимум бустеров: " << _maxCount);
	}

	MyInventory::MyInventory(const std::vector<std::string> boosters)
		: _boosters(boosters),
		_maxCount(5)
	{
		LOG_INFO("MyInventory создан. Максимум бустеров: " << _maxCount);
		overallBoosterCount += static_cast<int>(_boosters.size());
	}

	MyInventory::MyInventory(const std::map<std::string, int> boostersMap)
		: _boostersMap(boostersMap),
		_maxCount(5)
	{
		LOG_INFO("MyInventory создан. Максимум бустеров: " << _maxCount);
	}

	MyInventory::~MyInventory()
	{
		overallBoosterCount -= static_cast<int>(_boosters.size());
		LOG_INFO("MyInventory уничтожен.");
	}

	int MyInventory::GetMaxCount()
	{
		return _maxCount;
	}

	void MyInventory::SetMaxCount(const int maxCount)
	{
		_maxCount = maxCount;
	}

	void MyInventory::AddBooster(const std::string booster)
	{
		if (static_cast<int>(_boosters.size()) >= _maxCount) {
			LOG_INFO("Максимальное количество бустеров превышено.");
			return;
		}

		_boosters.push_back(booster);
		++overallBoosterCount;
	}

	void MyInventory::DeleteBooster()
	{
		if (_boosters.empty()) {
			LOG_INFO("Список бустеров пуст.");
			return;
		}

		_boosters.pop_back();
		--overallBoosterCount;
	}

	void MyInventory::LogInfo()
	{
		const char* separator = ""; //изменяемый указатель указывает на конст данные
		std::string info = "Бустеры: ";

		//всегда ставим запятую перед элементом, кроме первого
		for (const auto& booster : _boosters) {
			info += separator;
			info += booster;
			separator = ", ";
		}
		LOG_INFO(info);
	}

	int MyInventory::GetOverallBoosters()
	{
		return overallBoosterCount;
	}

	void MyInventory::AddBoosterToMap(const std::string name)
	{
		int totalItems(0);
		for (const auto& booster : _boostersMap) {
			totalItems += booster.second;
		}

		if (totalItems < _maxCount) {
			++_boostersMap[name];
		}
		else {
			LOG_INFO("Максимальное количество бустеров превышено.");
		}
	}

	void MyInventory::DeleteBoosterFromMap(const std::string name)
	{
		auto it = _boostersMap.find(name);
		if (it != _boostersMap.end()) {
			if (--it->second == 0) {
				_boostersMap.erase(it);
			}
		}
		else {
			LOG_INFO("Такого бустера нет.");
		}		
	}

	void MyInventory::LogInfoFromMap()
	{
		if (_boostersMap.empty()) {
			LOG_INFO("Список бустеров пуст");
			return;
		}

		std::string boostersList {};
		const char* separator = "";
		for (const auto& booster : _boostersMap) {
			boostersList += separator;
			boostersList += booster.first + " (" + std::to_string(booster.second) + ")";
			separator = ", ";
		}

		LOG_INFO("Бустеры: " << boostersList);
	}
}
