//◦ Playrix ◦
#pragma once
#include <Visual/Behaviour/Behaviour.h>

namespace GameProject::CoreGame
{
	/// @category(CoreGame)
	class StripObjectBehaviour : public Visual::Behaviour
	{
		VISUAL_CLASS()
	public:
		using Ptr = Core::IntrusivePtr<StripObjectBehaviour>;

	protected:
		void OnStart() override;

		void Update(float dt) override;

	private:
		/// @property @tooltip(Длина объекта)
		float _objectLength = 0.0;

		/// @property @tooltip(Расстояние до конца текущего объекта, при котором перемещаем вперед отстающий объект)
		float _boundaryDistance = 0.0;

		float _lastSwapDistance1 = 0.0;
		float _lastSwapDistance2 = 0.0;

		/// @property @tooltip(Начальный отстающий объект)
		Visual::NodeRef _firstObject;

		/// @property (Начальный текущий объект)
		Visual::NodeRef _secondObject;

		/// @property @tooltip(Передвинуть сначала firstObject)
		bool _moveFirstObject = false;
	};
}
