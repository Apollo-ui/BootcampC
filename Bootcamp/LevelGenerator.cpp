//◦ Playrix ◦
#include <stdafx.h>
#include <CoreGame/Data/RandomUtils.h>
#include "StripObjectBehaviour.h"
#include "LevelGenerator.h"
#include <Codegen/LevelGenerator.generated.hpp>

namespace GameProject::CoreGame
{
	void LevelGenerator::OnEnabled()
	{
		const auto& scene = GetScene();
		const auto& locator = _targetLocator.Get(*scene);
		if (!locator) {
			Halt("Нет локатора '" + _targetLocator.GetLocatorName() + "'!");
		}

		if (const auto& loc = locator.Get()) {
			_targetTransform = &loc->GetTransform();
		}

		TriggerGenerate(0);
	}

	void LevelGenerator::OnDisabled()
	{
	}

	void LevelGenerator::Update(float)
	{
		if (!_active) {
			return;
		}

		if (!_targetTransform) {
			return;
		}

		auto currentPosition = GetTransform().GetWorldPosition();
		auto targetPosition = _targetTransform->GetWorldPosition();

		const auto& latestLevel = levels_.back();
		const auto& generationPos = latestLevel.GetTransform().GetWorldPosition2D();
		if (targetPosition.x - generationPos.x > _triggerDistance) {
			TriggerGenerate(generationPos.x + _levelSize.x);
		}
	}

	void LevelGenerator::TriggerGenerate(float currentPosition)
	{
		const auto& scene = GetScene();
		auto layer = _layer.Get();
		if (!layer) {
			return;
		}

		// Если количетство созданных уровней больше чем допустимо, удаляем самый поздний
		if (layer.NumChildren() >= static_cast<size_t>(_countActiveLevels)) {
			auto earlierLevel = levels_.front();
			levels_.pop_front();
			earlierLevel.Destroy();
		}

		// Создаем новый уровень как ноду и потом генерируем в ней объекты
		const auto& newNode = layer.InstantiateToTree(_levelPrefab.GetAssetId());
		newNode.GetTransform().SetWorldPosition2D(Core::FPoint { currentPosition, 0 });
		Generate(currentPosition, newNode);
		levels_.push_back(newNode);
	}

	void GameProject::CoreGame::LevelGenerator::Generate(float offset, const Visual::Node& node)
	{
		if (_items.size() == 0) {
			return;
		}

		const auto startPos = GetTransform().GetWorldPosition2D();
		for (auto i = 0; i < _numItems; i++) {
			auto newItemPos = startPos + Core::FPoint { offset + Core::Math::random(0.0f, _levelSize.x), Core::Math::random(0.0f, _levelSize.y) };
			size_t randomIndex = getRandomValueWithWeights(_items);
			const auto& prefab = _items[randomIndex].prefab;
			auto newNode = node.InstantiateToTree(prefab.GetAssetId());
			newNode.GetTransform().SetWorldPosition2D(newItemPos);
		}
	}

	bool LevelGenerator::OnHandles(Editor::IHandleTool& handleTool)
	{
		static auto drawColor = Core::Color(0xff00aa00u);
		static Visual::Vector<Core::Vector3> points;

		points.push_back(Core::Vector3(0.0f, 0.0f, 0.0f));
		points.push_back(Core::Vector3(_levelSize.x, 0.0f, 0.0f));
		points.push_back(Core::Vector3(_levelSize.x, _levelSize.y, 0.0f));
		points.push_back(Core::Vector3(0.0f, _levelSize.y, 0.0f));

		handleTool.DrawPolyLine(points, true, drawColor);

		points.clear();

		bool changed = false;

		{
			Core::Vector3 position(_levelSize.x, 0.0f, 0.0f);
			if (handleTool.PointHandle(position, Editor::PointHandleConstraint::X, drawColor)) {
				_levelSize.x = std::max(0.01f, position.x);
				changed = true;
			}
		}

		{
			Core::Vector3 position(0.0f, _levelSize.y, 0.0f);
			if (handleTool.PointHandle(position, Editor::PointHandleConstraint::Y, drawColor)) {
				_levelSize.y = std::max(0.01f, position.y);
				changed = true;
			}
		}

		{
			Core::Vector3 position(_levelSize.x, _levelSize.y, 0.0f);
			if (handleTool.PointHandle(position, Editor::PointHandleConstraint::XY, drawColor)) {
				_levelSize.x = std::max(0.01f, position.x);
				_levelSize.y = std::max(0.01f, position.y);
				changed = true;
			}
		}

		return changed;
	}
}
