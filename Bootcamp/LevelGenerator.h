//◦ Playrix ◦
#pragma once

#include <Visual/Behaviour/Behaviour.h>
#include <Visual/Behaviour/LocatorBehaviour.h>
#include "LevelData.h"

#if VSO_EDITOR_ENABLED
#include <Editor/Editors/IHandleTool.h>
#endif

namespace GameProject::CoreGame
{
	/// @category(CoreGame)
	class LevelGenerator : public Visual::Behaviour
	{
		VISUAL_CLASS()

	public:
		using Ptr = Core::IntrusivePtr<LevelGenerator>;

		void Update(float dt) override;

	private:
		void TriggerGenerate(float generatePosition);

		void Generate(float generatePosition, const Visual::Node& levelLayer);

		void OnEnabled() override;
		void OnDisabled() override;

#if VSO_EDITOR_ENABLED
		bool OnHandles(Editor::IHandleTool& handleTool) override;
#endif

		/// @property @tooltip(Расстояние которое нужно пройти для генерации нового уровня)
		float _triggerDistance = 2000;

		/// @property @tooltip(Размеры уровня, на котором генерируем награды)
		Core::FPoint _levelSize;

		/// @property @tooltip(Количество наград на уровне)
		int _numItems = 15;

		/// @property @tooltip(Типы наград)
		Visual::Vector<LevelItem> _items;

		/// @property @tooltip(Шаблон уровня)
		Visual::AssetRef<Visual::SceneObject> _levelPrefab;

		/// @property @tooltip(Handle для генерации уровня)
		Visual::NodeRef _layer;

		/// @property @tooltip(Объект относительно которого рассчитываем дистанцию)
		Visual::LocatorRef _targetLocator;

		/// @property @tooltip(Количество активных уровней) @range(0, 100)
		int _countActiveLevels = 2;

		Visual::Transform* _targetTransform;

		std::deque<Visual::Node> levels_;
		bool _active = true;
	};
}
