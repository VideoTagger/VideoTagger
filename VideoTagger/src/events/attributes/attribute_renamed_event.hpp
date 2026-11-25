#pragma once
#include "attribute_event.hpp"

namespace vt
{
	class attribute_renamed_event : public attribute_event
	{
	public:
		attribute_renamed_event(const std::string& tag_name, const std::string& attribute_name, const std::string& new_name, bool renamed) :
			attribute_event{ tag_name, attribute_name }, new_name_{ new_name }, renamed_{ renamed } {}

	private:
		std::string new_name_;
		bool renamed_;

	public:
		const std::string& new_name() const
		{
			return new_name_;
		}

		bool renamed() const
		{
			return renamed_;
		}
	};
}
