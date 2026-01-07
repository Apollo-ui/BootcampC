//◦ Playrix ◦
#pragma once

#include "PlaneControlsBehaviour.h"
#include <Visual/Behaviour/Behaviour.h>
#include <Visual/UI/InputManager/AdvancedInputHandler.h>

namespace GameProject::CoreGame
{
	class PlaneControlsBehaviour;

	class PlaneInputHandler : public Visual::UI::AdvancedInputHandler
	{
	public:
		PlaneInputHandler(PlaneControlsBehaviour& owner);

	protected:
		bool HitTestCheck(const Visual::UI::PointerData& pointerData) const override;
		void OnPress(const Core::IPoint& point) override;
		void OnPressCancel() override;
		void OnRelease(const Core::IPoint& point) override;

	private:
		PlaneControlsBehaviour& _owner;
	};
}
