#pragma once
#include <string>
namespace GameProject::CoreGame
{
	class Booster
	{
	private:
		std::string _name;

	public:
		Booster();
		Booster(const std::string);
		
		virtual ~Booster();

		std::string GetName();
		void SetName(const std::string);
		void Use();
		virtual std::string GetType() const;
	};
}
