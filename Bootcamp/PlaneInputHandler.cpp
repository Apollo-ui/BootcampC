//◦ Playrix ◦
#include "stdafx.h"

#include "PlaneInputHandler.h"
#include "PlaneControlsBehaviour.h"

namespace GameProject::CoreGame
{
	PlaneInputHandler::PlaneInputHandler(PlaneControlsBehaviour& owner)
		: _owner(owner)
	{}

	bool PlaneInputHandler::HitTestCheck(const Visual::UI::PointerData&) const
	{
		return true;
	}

	void PlaneInputHandler::OnPress(const Core::IPoint&)
	{
		_owner.OnPress();
	}

	void PlaneInputHandler::OnPressCancel()
	{
		_owner.OnRelease();
	}

	void PlaneInputHandler::OnRelease(const Core::IPoint&)
	{
		_owner.OnRelease();
	}
}
