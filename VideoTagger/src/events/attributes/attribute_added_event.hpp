#pragma once
#include "attribute_event.hpp"

namespace vt
{
	class attribute_added_event : public attribute_event
	{
	public:
		attribute_added_event(const std::string& tag_name, const std::string& attribute_name, bool added) :
			attribute_event{ tag_name, attribute_name }, added_{ added } {}
	private:
		bool added_;

	public:
		constexpr bool added() const
		{
			return added_;
		}
	};
}
