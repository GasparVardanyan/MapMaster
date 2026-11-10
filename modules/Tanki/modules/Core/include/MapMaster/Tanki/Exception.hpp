# pragma once

# include <exception>
# include <string>
# include <utility>

namespace MapMaster::Tanki {

// NOLINTNEXTLINE(clazy-copyable-polymorphic)
class Exception : public std::exception {
public:
	explicit Exception (std::string what = "MapMaster::Tanki::Exception")
		: m_what (std::move (what))
	{}

	Exception (const Exception &) = default;
	Exception (Exception &&) = default;
	Exception & operator= (const Exception &) = default;
	Exception & operator= (Exception &&) = default;
	~Exception () override = default;

	[[nodiscard]] const char * what () const noexcept override {
		return m_what.c_str ();
	}

protected:
	// NOLINTNEXTLINE(cppcoreguidelines-non-private-member-variables-in-classes)
	std::string m_what;
};

}  // namespace MapMaster::Tanki
