//◦ Playrix ◦

#include "StripObjectBehaviour.h"
#include <Codegen/StripObjectBehaviour.generated.hpp>

#include <CoreGame/Data/GameData.h>
#include <Game/StateManager/GameStateManager.h>

namespace GameProject::CoreGame
{
	void StripObjectBehaviour::OnStart()
	{
		auto object1 = _firstObject.Get();
		if (!object1) {
			LOG_WARN("Нет объекта 1");
			return;
		}
		auto object2 = _secondObject.Get();
		if (!object2) {
			LOG_WARN("Нет объекта 2");
			return;
		}

		// Первый объект
		auto& tform1 = object1.GetTransform();
		auto pos1 = tform1.GetWorldPosition2D();
		_lastSwapDistance1 = pos1.x;

		// Второй объект
		auto& tform2 = object2.GetTransform();
		auto pos2 = tform2.GetWorldPosition2D();
		_lastSwapDistance2 = pos2.x;
	}

	void StripObjectBehaviour::Update(float)
	{
		if (auto data = Game::GameStateManager::FindValue<GameData>()) {
			auto object1 = _firstObject.Get();
			if (!object1) {
				LOG_WARN("Нет объекта 1");
				return;
			}
			auto object2 = _secondObject.Get();
			if (!object2) {
				LOG_WARN("Нет объекта 2");
				return;
			}

			auto& tform1 = object1.GetTransform();
			auto pos1 = tform1.GetWorldPosition2D();

			auto& tform2 = object2.GetTransform();
			auto pos2 = tform2.GetWorldPosition2D();

			// Опеределяем расстояние до конца текущего объекта
			float currentMoveDiff = [&]() {
				if (_moveFirstObject) {
					return _lastSwapDistance1 + _objectLength - data->distance;
				}
				else {
					return _lastSwapDistance2 + _objectLength - data->distance;
				}
			}();

			if (currentMoveDiff < _boundaryDistance) {
				if (_moveFirstObject) {
					// Перемещаем начало первого объекта в конец второго
					pos1.x = pos2.x + _objectLength;
					tform1.SetWorldPosition2D(pos1);
					_lastSwapDistance1 = pos1.x;
				}
				else {
					// Перемещаем начало второго объекта в конец первого
					pos2.x = pos1.x + _objectLength;
					tform2.SetWorldPosition2D(pos2);
					_lastSwapDistance2 = pos2.x;
				}
				_moveFirstObject = !_moveFirstObject;
			}
		}
	}
}
