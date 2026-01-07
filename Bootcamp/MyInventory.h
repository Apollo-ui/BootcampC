//◦ Playrix ◦
#pragma once

namespace GameProject::CoreGame
{
	class MyInventory
	{
	private:
		int _maxCount;						//целое число для хранения максимального количества бустеров.
		std::vector<std::string> _boosters;	//вектор строк для хранения списка бустеров.
		static int overallBoosterCount;		//счетчик всех бустеров во всех экземплярах класса.
		std::map<std::string, int> _boostersMap;

	public:
		MyInventory();
		MyInventory(const std::vector<std::string>);
		MyInventory(const std::map<std::string, int>);
		~MyInventory();

		int GetMaxCount();
		void SetMaxCount(const int);
		void AddBooster(const std::string);
		void DeleteBooster();
		void LogInfo();
		static int GetOverallBoosters();
		void AddBoosterToMap(const std::string);
		void DeleteBoosterFromMap(const std::string);
		void LogInfoFromMap();
	};
}
