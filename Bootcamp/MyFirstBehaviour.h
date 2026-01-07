//◦ Playrix ◦
#pragma once
#include <Visual/Behaviour/Behaviour.h>

namespace GameProject::CoreGame
{
	/// @category(Bootcamp) @name(MyFirstBehaviour)
	class MyFirstBehaviour : public Visual::Behaviour
	{
		VISUAL_CLASS()

	protected:
		void OnStart() override;

	private:
		void Lesson1_2();
		void Lesson1_3();
		void Lesson1_4();
		void Lesson2_1();
		void Lesson2_2();
		void Lesson3_1();
		void Lesson3_2();
		void Lesson4_1();
		void Lesson4_2();
		void Lesson4_4();
		void Lesson4_5();
		void Lesson5_1();
		void Lesson5_2();
		void Lesson5_3();
		void Lesson6_1();
		void Lesson6_2();
		void Lesson6_3();
		void Lesson6_4();
		void Lesson6_5();
		void Lesson6_6();
		void Lesson6_7();
		void Lesson6_8();
		void Lesson6_9();
		void Lesson7_1();
		void Lesson8_1();
	};
}
