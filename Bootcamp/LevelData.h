//◦ Playrix ◦
#pragma once

namespace GameProject::CoreGame
{
	struct LevelItem : Visual::Serializable
	{
		VISUAL_STRUCT()

		// Используется в Random Utils
		bool skipWeight() const { return false; }
		float getWeight() const { return weight; }

		/// @property
		Visual::AssetRef<Visual::SceneObject> prefab;

		/// @property
		float weight = 1;
	};
}
