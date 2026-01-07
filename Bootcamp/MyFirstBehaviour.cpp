//◦ Playrix ◦
#include "stdafx.h"
#include "MyFirstBehaviour.h"
#include <Codegen/MyFirstBehaviour.generated.hpp>
#include <sstream> //для std::ostringstream
//#include <string> //для работы со строками
#include "MyInventory.h"
#include "Booster.h"
#include "TimerBooster.h"
#include "FirstBooster.h"
#include "SecondBooster.h"

namespace GameProject::CoreGame
{
	#pragma region Блок для объявлений функций

	std::string FormatFloat(float value, int count);
	float CalculateFuelTanksCost(int tankCount, float tankCost = 500.0f);
	float CalculateFuelTanksCost(int tankCount, float tankCost, int saleAmountPercent);
	float RefillFuel(float fuelCurrent, float fuelFilled);
	std::string UpdateBoosterTypeByValue(std::string typeOld, const std::string& typeNew);
	std::string& UpdateBoosterTypeByReference(std::string& typeOld, const std::string& typeNew);
	std::string* UpdateBoosterTypeByPointer(std::string* typeOld, const std::string& typeNew);
	std::string& UpdateBoosterTypeByValueError(std::string typeOld, const std::string& typeNew);

	#pragma endregion

	void MyFirstBehaviour::OnStart()
	{
		Lesson8_1();
	}

	void MyFirstBehaviour::Lesson1_2()
	{
		LOG_INFO("Task 1.2");
	}
	void MyFirstBehaviour::Lesson1_3()
	{
		LOG_INFO("Task 1.3");

		//Первая буква имени игрока-пилота
		char playerNameLetterFirst('a');
		//Текущий уровень топлива самолета
		float planeFuelCurrent(5.5f);
		//Максимальный уровень топлива самолета
		float planeFuelMax(10.0f);
		//Количество собранных монет
		unsigned int coinCollectedCount(2);
		//Текущий уровень пилота самолета
		int playerLevelCurrent(45);
		//Сила гравитации
		float gravityForce(9.83f);
		//Самолет в полете
		bool isPlaneFly(false);

		LOG_INFO("Первая буква имени игрока-пилота: " << playerNameLetterFirst);
		LOG_INFO("Текущий уровень топлива самолета: " << planeFuelCurrent << "л"
													  << "/" << planeFuelMax << "л");
		LOG_INFO("Количество собранных монет: " << coinCollectedCount);
		LOG_INFO("Текущий уровень пилота самолета: " << playerLevelCurrent);
		LOG_INFO("Сила гравитации: " << FormatFloat(gravityForce, 4) << " м/c^2");
		LOG_INFO("Самолет в полете: " << isPlaneFly);
	}
	void MyFirstBehaviour::Lesson1_4()
	{
		LOG_INFO("Task 1.4");

		//уровень опыта игрока
		int playerLevelCurrent(0);
		//скорость самолета км\ч
		float planeSpeedAverage(800.0f);
		//расстрояние самолета км
		float planeDistance(1600.0f);
		//потребление литров топлива в час
		float planeFuelConsumptionPerH(323.56f);
		//цена топлива за литр
		float planeFuelPrice(50.0f);

		//время в пути в часах
		float planeFlyTime;
		//стоимость полета
		float planeFlyCost;

		planeFlyTime = planeDistance / planeSpeedAverage;
		LOG_INFO("Рассчитайте время в пути: " << planeFlyTime << "ч");
		
		LOG_INFO("Инкрементируйте уровень опыта игрока: " << ++playerLevelCurrent);

		planeFlyCost = planeFlyTime * (planeFuelConsumptionPerH * planeFuelPrice);
		LOG_INFO("Рассчитайте стоимость полета: " << FormatFloat(planeFlyCost, 2));

	}
	void MyFirstBehaviour::Lesson2_1()
	{
		LOG_INFO("Task 2.1");

		// самолет 1 - количество топлива на данный момент
		float plane1FuelCurrent(153.5f);
		// самолет 2 - количество топлива на данный момент
		float plane2FuelCurrent(-153.5f);
		// максимальное количество топлива
		float planeFuelMax(1000.0f);
		// допустимая погрешность
		const float eps = 0.001f;
		// ниже этого значения предупреждаем игрока о количестве топлива (не включительно)
		int planeFuelWarningValue = 20;
		
		// закоментриуем чтобы посмотреть на сравнение с эпсилоном
		//
		////если значения топлива ввели отрицательные - записываем как 0 топлива
		//if (plane1FuelCurrent <= 0) {
		//	plane1FuelCurrent = 0;
		//}
		//if (plane2FuelCurrent <= 0) {
		//	plane2FuelCurrent = 0;
		//}

		// количество топлива на данный момент в процентах
		float plane1FuelCurrentPercent = plane1FuelCurrent * 100 / planeFuelMax;
		float plane2FuelCurrentPercent = plane2FuelCurrent * 100 / planeFuelMax;

		// вывод информации для самолета 1
		LOG_INFO("Самолет 1.Текущий уровень топлива самолета: " << plane1FuelCurrent << "л"
																<< "/" << planeFuelMax << "л");
		LOG_INFO("[Самолет 1.Расчет процентов = " << plane1FuelCurrentPercent << "%]");

		// сначала проверим минимум
		if (plane1FuelCurrentPercent < eps) {
			// все что меньше погрешности считаем как 0.
			LOG_INFO("Самолет 1.Текущий процент топлива: 0%");
			LOG_INFO("Самолет 1.Топливо закончилось!");
		}
		// проверим нижнюю границу
		else if (plane1FuelCurrentPercent - planeFuelWarningValue < eps) {
			// здесь считаем растояние до заданной границы и сравниваем с погрешностью
			LOG_INFO("Самолет 1.Текущий процент топлива: " << FormatFloat(plane1FuelCurrentPercent, 2) << "%");
			LOG_INFO("Самолет 1.Топливо на исходе!");
		}
		else {
			LOG_INFO("Самолет 1.Текущий процент топлива: " << FormatFloat(plane1FuelCurrentPercent, 2) << "%");
			LOG_INFO("Самолет 1.Топливо в норме!");
		}
		
		// вывод информации для самолета 2
		LOG_INFO("Самолет 2.Текущий уровень топлива самолета: " << plane2FuelCurrent << "л"
																<< "/" << planeFuelMax << "л");
		LOG_INFO("[Самолет 2.Расчет процентов = " << plane2FuelCurrentPercent << "%]");

		// сначала проверим минимум
		if (plane2FuelCurrentPercent < eps) {
			// все что меньше погрешности считаем как 0.
			LOG_INFO("Самолет 2.Текущий процент топлива: 0%");
			LOG_INFO("Самолет 2.Топливо закончилось!");
		}
		//проверим нижнюю границу
		else if (plane2FuelCurrentPercent - planeFuelWarningValue < eps) {
			// здесь считаем растояние до заданной границы и сравниваем с погрешностью
			LOG_INFO("Самолет 2.Текущий процент топлива: " << FormatFloat(plane2FuelCurrentPercent, 2) << "%");
			LOG_INFO("Самолет 2.Топливо на исходе!");
		}
		else {
			LOG_INFO("Самолет 2.Текущий процент топлива: " << FormatFloat(plane2FuelCurrentPercent, 2) << "%");
			LOG_INFO("Самолет 2.Топливо в норме!");
		}
	}
	void MyFirstBehaviour::Lesson2_2()
	{
		LOG_INFO("Task 2.2");

		//количество топлива на данный момент
		float planeFuelCurrent(1000.0f);
		//потребление топлива л\ч
		float planeFuelConsumptionPerH(150.0f);
		//часов в полете
		int timeCurrentH(0);
		//максимальное количество часов в полете
		int timeMaxH(10);

		LOG_INFO("Цикл while. Топливо: " << planeFuelCurrent << " литров.");
		while (planeFuelCurrent >= planeFuelConsumptionPerH) {
			++timeCurrentH;
			planeFuelCurrent = planeFuelCurrent - planeFuelConsumptionPerH;
			LOG_INFO("Прошло: " << timeCurrentH << " час, топливо: " << FormatFloat(planeFuelCurrent, 2) << " литров.");
		}
		LOG_INFO("Оставшееся топливо: " << FormatFloat(planeFuelCurrent, 2) << " литров. Нужно хотя бы " << planeFuelConsumptionPerH << " л топлива.");

		planeFuelCurrent = 1000.0f;
		planeFuelConsumptionPerH = 200.0f;
		LOG_INFO("Цикл for. Топливо: " << planeFuelCurrent << " литров.");

		//цикл полета 10 часов
		for (timeCurrentH = 1; timeCurrentH <= timeMaxH; ++timeCurrentH) {
			//если топливо закончилось - останавливаем цикл
			if (planeFuelCurrent < planeFuelConsumptionPerH)
				break;

			//пропускаем каждый третий час
			if (timeCurrentH % 3 == 0)
				continue;

			planeFuelCurrent = planeFuelCurrent - planeFuelConsumptionPerH;
			LOG_INFO("Прошло: " << timeCurrentH << " час, топливо: " << FormatFloat(planeFuelCurrent, 2) << " литров.");
		}
		LOG_INFO("Оставшееся топливо: " << FormatFloat(planeFuelCurrent, 2) << " литров. Нужно хотя бы " << planeFuelConsumptionPerH << " л топлива.");
	}
	void MyFirstBehaviour::Lesson3_1()
	{
		LOG_INFO("Task 3.1");

		//Текущий уровень топлива
		float planeFuelCurrent(1000.0f);
		//Максимальный уровень топлива
		float planeFuelMax(5000.0f);
		//Стоимость одного бака
		float tankCost(500.0f);
		//Количество топлива в одном баке
		float tankCapacity(200.0f);
		//Количество купленных баков
		int tankCount(3);

		//На сколько л топлива пополнили бак самолета
		int planeFuelRestored = tankCount * tankCapacity;
		//считаем стоимость купленных баков
		float costPurchasedFuelTanks = CalculateFuelTanksCost(tankCount, tankCost);
		//пополняем бак самолета
		planeFuelCurrent = RefillFuel(planeFuelCurrent, planeFuelRestored);
		
		LOG_INFO("Стоимость покупки баков топлива: " << FormatFloat(costPurchasedFuelTanks, 2) << " драм.");
		LOG_INFO("Текущий уровень топлива самолета: " << planeFuelCurrent << "л"
													  << "/" << planeFuelMax << "л");
	}
	void MyFirstBehaviour::Lesson3_2()
	{
		LOG_INFO("Task 3.2");

		//Стоимость одного бака по умолчанию
		const float tankCostDefault(500.0f);
		//Стоимость одного бака
		const float tankCost(600.0f);
		//Количество купленных баков
		const int tankCount(3);
		//Процент скидки на покупку топлива
		const int saleAmountPercent(25);
				
		//Считаем стоимость купленных баков с ценой по умолчанию за 500 драм (см. объявление функции)
		float costPurchasedFuelTanks = CalculateFuelTanksCost(tankCount);
		LOG_INFO("Стоимость покупки "
				 << tankCount << " баков топлива (" << tankCostDefault << " драм за бак): " << FormatFloat(costPurchasedFuelTanks, 2) << " драм.");

		//Считаем стоимость купленных баков со скидкой
		costPurchasedFuelTanks = CalculateFuelTanksCost(tankCount, tankCost, saleAmountPercent);
		LOG_INFO("[Скидка " << saleAmountPercent << "%!] Стоимость покупки "
							<< tankCount << " баков топлива (" << tankCost << " драм за бак): " << FormatFloat(costPurchasedFuelTanks, 2) << " драм.");

	}

	void MyFirstBehaviour::Lesson4_1()
	{
		LOG_INFO("Task 4.1");

		float boosterPosX[5] = { 100.0f, 250.0f, 400.0f, 550.0f, 700.0f };
		for (int i = 0; i < 5; ++i) {
			LOG_INFO("Позиция бустера # " << i + 1 << ": " << boosterPosX[i]);
		}
	}

	void MyFirstBehaviour::Lesson4_2()
	{
		LOG_INFO("Task 4.2");

		//int i(0);
		//for (float array : { 100.0f, 250.0f, 400.0f, 550.0f, 700.0f }) {
		//	LOG_INFO("Позиция бустера # " << ++i << ": " << array);
		//}
		
		// Доп задание
		LOG_INFO("В теле цикла к каждому следующему значению прибавляем предыдущее.");
		float previousPosition(0.0f);
		int i(0);

		LOG_INFO("Итерации по фактически константному initializer_list. Суммируем с предыдущим:");
		for (float position : { 100.0f, 250.0f, 400.0f, 550.0f, 700.0f }) {
			position += previousPosition;
			previousPosition = position;
			LOG_INFO("Позиция бустера # " << ++i << ": " << position);
		} /* Здесь на initializer_list никак не можем влиять. */
		
		LOG_INFO("Массив создан: 100.0f, 250.0f, 400.0f, 550.0f, 700.0f");
		float boosterPositionX[] = { 100.0f, 250.0f, 400.0f, 550.0f, 700.0f };

		LOG_INFO("Итерации с нормальным массивом.");

		LOG_INFO("Вариант #1. Суммируем с предыдущим:");
		previousPosition = 0.0f;
		i = 0;
		for (float position : boosterPositionX) {
			position += previousPosition;
			previousPosition = position;
			LOG_INFO("Позиция бустера # " << ++i << ": " << position);
		} /* position - копия массива, суммируем и выводим копию не трогая массив */

		LOG_INFO("Смотрим на данные исходного массива:");
		i = 0;
		for (const float position : boosterPositionX) {
			LOG_INFO("Позиция бустера # " << ++i << ": " << position);
		}
		LOG_INFO("Данные массива не изменились.");

		LOG_INFO("Вариант #2. Суммируем с предыдущим:");
		previousPosition = 0.0f;
		i = 0;
		for (const float originalPosition : boosterPositionX) {
			float position = originalPosition + previousPosition;
			previousPosition = position;
			LOG_INFO("Позиция бустера # " << ++i << ": " << position);
		} /* Создали копию, но запретили изменять */

		LOG_INFO("Смотрим на данные исходного массива:");
		i = 0;
		for (const float position : boosterPositionX) {
			LOG_INFO("Позиция бустера # " << ++i << ": " << position);
		}
		LOG_INFO("Данные массива не изменились.");
		
		LOG_INFO("Вариант #3. Меняем данные массива:");
		previousPosition = 0.0f;
		i = 0;
		for (float& positionRef : boosterPositionX) {
			positionRef += previousPosition;
			previousPosition = positionRef;
			LOG_INFO("Позиция бустера # " << ++i << ": " << positionRef);
		} /* Тут сделали ссылку на элемент массива, меняем массив */

		LOG_INFO("Смотрим на данные исходного массива:");
		i = 0;
		for (const float position : boosterPositionX) {
			LOG_INFO("Позиция бустера # " << ++i << ": " << position);
		}
		LOG_INFO("Данные массива изменились.");
				
		LOG_INFO("Дополнительно.");
		LOG_INFO("Обращаемся к массиву для чтения без создания копии (рекомендуется):");
		i = 0;
		for (const float &positionRef : boosterPositionX) {
			LOG_INFO("Позиция бустера # " << ++i << ": " << positionRef);
		} /* Т.е. этот формат желателен по умолчанию, и все предыдущие вызовы на чтение массива должны были быть такими */
	}

	void MyFirstBehaviour::Lesson4_4()
	{
		LOG_INFO("Task 4.4");

		std::vector<float> boosterPosX = { 100.0f, 250.0f, 400.0f, 550.0f, 700.0f };

		int i(0);
		for (float arrayElement : boosterPosX) {
			LOG_INFO("Позиция бустера # " << ++i << ": " << arrayElement);
		}

		boosterPosX.push_back(800); // Добавим в конец вектора
		boosterPosX.insert(boosterPosX.begin(), 1000); //Добавим в начало

		LOG_INFO("[Обновили вектор]");

		i = 0;
		for (float arrayElement : boosterPosX) {
			LOG_INFO("Позиция бустера # " << ++i << ": " << arrayElement);
		}
	}

	void MyFirstBehaviour::Lesson4_5()
	{
		LOG_INFO("Task 4.5");

		std::vector<float> boosterPosX = { 100.0f, 250.0f, 400.0f, 550.0f, 700.0f };

		std::string prefix1("Event1_");
		std::string prefix2("Event2_");
		std::string currBooster("Booster1");
		std::string logMessage = prefix1 + currBooster + " " + std::to_string(boosterPosX[0]) + " m";

		LOG_INFO("Исходная строка лога: " << logMessage);

		logMessage.replace(0, prefix1.size(), prefix2);
		LOG_INFO("Измененная строка лога: " << logMessage);
	
	}

	void MyFirstBehaviour::Lesson5_1()
	{
		LOG_INFO("Task 5.1");

		std::string currBooster("Booster1");
		float boosterPosX(300.0f);

		// Объявляем указатель и инициализируем его адресом переменной
		std::string *currBoosterPtr = &currBooster;
		float *boosterPosXPtr = &boosterPosX;

		//Вытаскиваем значение, на которое указывает указатель
		LOG_INFO("Тип бустера: " << *currBoosterPtr);
		LOG_INFO("Позиция бустера: " << *boosterPosXPtr);

		// Ячейка с данным адресом (т.е. переменная) равна новому значению
		*currBoosterPtr = "Booster2";
		*boosterPosXPtr = 500.0f;

		//Вытаскиваем значение, на которое указывает указатель
		LOG_INFO("Новый тип бустера: " << *currBoosterPtr); 
		LOG_INFO("Новая позиция бустера: " << *boosterPosXPtr);
	}

	void MyFirstBehaviour::Lesson5_2()
	{
		LOG_INFO("Task 5.2");

		std::string currBooster("Booster1");
		LOG_INFO("Исходное значение типа бустера: " << currBooster);

		//UpdateBoosterTypeByValue
		UpdateBoosterTypeByValue(currBooster, "Booster2");
		LOG_INFO("UpdateBoosterTypeByValue. Тип бустера: " << currBooster);

		//UpdateBoosterTypeByReference
		UpdateBoosterTypeByReference(currBooster, "Booster3");
		LOG_INFO("UpdateBoosterTypeByReference. Тип бустера: " << currBooster);

		//UpdateBoosterTypeByPointer
		UpdateBoosterTypeByPointer(&currBooster, "Booster1");
		LOG_INFO("UpdateBoosterTypeByPointer. Тип бустера: " << currBooster);
	}

	void MyFirstBehaviour::Lesson5_3()
	{
		LOG_INFO("Task 5.3");

		std::string currBooster("Booster1");
		LOG_INFO("Исходное значение типа бустера: " << currBooster);

		currBooster = UpdateBoosterTypeByValue(currBooster, "Booster2");
		LOG_INFO("UpdateBoosterTypeByValue. Тип бустера: " << currBooster);

		std::string& boosterOldValeRef = UpdateBoosterTypeByReference(currBooster, "Booster3");
		LOG_INFO("UpdateBoosterTypeByReference. Тип бустера: " << boosterOldValeRef);

		std::string* currBoosterPtr = &currBooster;
		currBoosterPtr = UpdateBoosterTypeByPointer(currBoosterPtr, "Booster1");
		LOG_INFO("UpdateBoosterTypeByPointer. Тип бустера:" << *currBoosterPtr);

		std::string currBoosterWrongValue = UpdateBoosterTypeByValueError(currBooster, "Booster55");
		LOG_INFO("UpdateBoosterTypeByValueError. Тип бустера: " << currBoosterWrongValue);
	}

	void MyFirstBehaviour::Lesson6_1()
	{
		LOG_INFO("Task 6.1");

		class Plane
		{
		public:
			std::string playerName;
			int playerLevelCurrent;
			float planeFuelCurrent;
			unsigned int coinCollectedCount;
			bool isPlaneFly;

			void LogInfo() {
				LOG_INFO("Имя пилота: " << playerName);
				LOG_INFO("Уровень пилота: " << playerLevelCurrent);
				LOG_INFO("Количество топлива: " << planeFuelCurrent);
				LOG_INFO("Собрано монет: " << coinCollectedCount);
				LOG_INFO("Самолет в полете: " << isPlaneFly);
			}
		};

		Plane playerPlane { "Apollo", 26, 350.0f, 555, true };
		playerPlane.LogInfo();
	}

	void MyFirstBehaviour::Lesson6_2()
	{
		LOG_INFO("Task 6.2");
		MyInventory test;
	}

	void MyFirstBehaviour::Lesson6_3()
	{
		LOG_INFO("Task 6.3");

		MyInventory inventory;
		inventory.SetMaxCount(55);
		LOG_INFO("Максимальное количество бустеров, которое можно хранить: " << inventory.GetMaxCount());
	}

	void MyFirstBehaviour::Lesson6_4()
	{
		LOG_INFO("Task 6.4");
		const std::vector<std::string> boostersStart { "Anchor", "Bomb", "Hammer" };

		MyInventory inventory(boostersStart);
		LOG_INFO("Максимальное количество бустеров, которое можно хранить: " << inventory.GetMaxCount());
		inventory.LogInfo();

		inventory.AddBooster("Line");
		inventory.LogInfo();

		inventory.DeleteBooster();
		inventory.LogInfo();
	}

	void MyFirstBehaviour::Lesson6_5()
	{
		LOG_INFO("Task 6.5");
		std::vector<std::string> boosters1 { "Anchor", "Bomb", "Hammer" };
		std::vector<std::string> boosters2 { "Line", "Arrow" };
		
		MyInventory inventory1(boosters1);
		inventory1.LogInfo();
		LOG_INFO("Общее количество бустеров " << MyInventory::GetOverallBoosters());

		MyInventory inventory2(boosters2);
		inventory2.LogInfo();
		LOG_INFO("Общее количество бустеров " << MyInventory::GetOverallBoosters());

		inventory1.DeleteBooster();
		inventory1.LogInfo();
		LOG_INFO("Общее количество бустеров " << MyInventory::GetOverallBoosters());
	}

	void MyFirstBehaviour::Lesson6_6()
	{
		LOG_INFO("Task 6.6");
		
		TimerBooster timerBooster("timerBooster1");
		LOG_INFO("Выводим название бустера: " << timerBooster.GetName());
		timerBooster.SetName("timerBooster55");
		LOG_INFO("Выводим новое название бустера: " << timerBooster.GetName());
	}

	void MyFirstBehaviour::Lesson6_7()
	{
		LOG_INFO("Task 6.7");

		Booster booster("Booster1");
		TimerBooster timerBooster("TimerBooster1", 5.5);
		LOG_INFO("Выводим название бустера: " << timerBooster.GetName());
		timerBooster.SetName("TimerBooster55");
		LOG_INFO("Выводим новое название бустера: " << timerBooster.GetName());
		timerBooster.SetDuration(10);
		LOG_INFO("Выводим новую длительность бустера: " << timerBooster.GetDuration());
		booster.Use();
		timerBooster.Use();
	}

	void MyFirstBehaviour::Lesson6_8()
	{
		LOG_INFO("Task 6.8");

		std::vector<Booster*> boosters {};
		FirstBooster firstBooster { "FirstBooster" };
		boosters.push_back(&firstBooster);
		SecondBooster secondBooster { "SecondBooster" };
		boosters.push_back(&secondBooster);
		TimerBooster timerBooster { "TimerBooster", 55.0 };
		boosters.push_back(&timerBooster);

		for (const auto &booster : boosters) {
			LOG_INFO("Бустер: " << booster->GetName() << " Тип: " << booster->GetType());
		}
	}

	void MyFirstBehaviour::Lesson6_9()
	{
		LOG_INFO("Task 6.9");

		std::vector<Booster> boosters {};
		FirstBooster firstBooster { "FirstBooster" };
		boosters.push_back(firstBooster);
		SecondBooster secondBooster { "SecondBooster" };
		boosters.push_back(secondBooster);
		TimerBooster timerBooster { "TimerBooster", 55.0 };
		boosters.push_back(timerBooster);

		for (const auto& booster : boosters) {
			LOG_INFO("Бустер: " << booster.GetType());
		}
	}

	void MyFirstBehaviour::Lesson7_1()
	{
		LOG_INFO("Task 7.1");

		std::map<std::string, int> boostersMap {
			{ "Booster1", 1 },
			{ "Booster2", 2 }
		};
		MyInventory inventory { boostersMap };

		LOG_INFO("Начальное состояние MyInventory");
		inventory.LogInfoFromMap();

		inventory.AddBoosterToMap("Booster3");
		inventory.DeleteBoosterFromMap("Booster1");

		LOG_INFO("Новое состояние MyInventory");
		inventory.LogInfoFromMap();
	}

	void MyFirstBehaviour::Lesson8_1()
	{
		LOG_INFO("Task 8.1");

		std::vector<Booster*> boosters;

		// Создание различных типов бустеров и добавление их в вектор
		FirstBooster booster1("Booster1");
		SecondBooster booster2("Booter2");
		TimerBooster timerBooster("TimerBooster", 5.0f);

		boosters.push_back(&booster1);
		boosters.push_back(&booster2);
		boosters.push_back(&timerBooster);

		// Лямбда-выражение для вывода информации о каждом бустере
		auto printBoosterInfo = [](const Booster* booster) {
			LOG_INFO("Бустер: " << booster->GetType());
		};

		// Использование лямбда-выражения для вывода информации о всех бустерах
		LOG_INFO("Информация о бустерах.");
		std::for_each(boosters.begin(), boosters.end(), printBoosterInfo);
	}

	#pragma region Блок для определений функций

	/*  Функция для форматирования float числа с нужным количеством знаков после запятой */
	std::string FormatFloat(float value, int count)
	{
		// Создаем строковый поток
		std::ostringstream oss;

		// Форматируем число и записываем в поток
		oss << std::fixed << std::setprecision(count) << value;

		// Получаем строку с форматированным значением
		return oss.str();
	}

	/*  Функция для расчета общей стоимости покупки всех баков.
	Принимает количество баков (целое число) и стоимость одного бака (число с плавающей точкой).
	Значение по умолчанию для стоимости задано в объявлении функции.
	Добавил const потому что входящие данные не изменяются.*/
	float CalculateFuelTanksCost(const int tankCount, const float tankCost)
	{
		return tankCount * tankCost;
	}

	/*  Функция для расчета общей стоимости покупки всех баков с учетом скидки.
	Принимает количество баков, стоимость одного бака и скидку (в процентах).
	Добавил const потому что входящие данные не изменяются.*/
	float CalculateFuelTanksCost(const int tankCount, const float tankCost, const int saleAmountPercent)
	{
		const float totalCostPercentage = 1 - (saleAmountPercent / 100.0f); //скобочки для читабельности :3 - здесь после расчета тоже не меняется
		return tankCount * tankCost * totalCostPercentage;
	}

	/*  Функция для пополнения запаса топлива.
	Принимает текущий уровень топлива (в литрах, число с плавающей точкой) и 
	количество топлива, добавленного после покупки баков (в литрах, число с плавающей точкой). */
	float RefillFuel(float fuelCurrent, float fuelRestored)
	{
		return fuelCurrent + fuelRestored;
	}

	//Обновление по значению
	std::string UpdateBoosterTypeByValue(std::string typeOld, const std::string& typeNew)
	{
		typeOld = typeNew;
		return typeOld;
	}

	//Обновление по ссылке
	std::string& UpdateBoosterTypeByReference(std::string& typeOld, const std::string& typeNew)
	{
		typeOld = typeNew;
		return typeOld;
	}

	//Обновление по адресу
	std::string* UpdateBoosterTypeByPointer(std::string* typeOld, const std::string& typeNew)
	{
		*typeOld = typeNew;
		return typeOld;
	}

	//Обновление по значению, но возвращаем ссылку
	std::string& UpdateBoosterTypeByValueError(std::string typeOld, const std::string& typeNew)
	{
		typeOld = typeNew;
		return typeOld;
	}
	/* Вернется пустое значение или мусор. Потому что:
		1. создаётся локальная переменная typeOld и инициализируется копией аргумента
		2. присвоили новое значение для typeOld
		3. вернули в caller ссылку на локальную переменную typeOld
		4. завершили функцию, typeOld уничтожилась
		5. когда в caller пишем в лог эти данные - там пусто или мусор тк объекта больше нет
	*/

	#pragma endregion


}	
