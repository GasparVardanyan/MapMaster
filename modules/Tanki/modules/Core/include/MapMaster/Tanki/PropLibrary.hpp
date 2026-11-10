# pragma once // NOLINT(portability-avoid-pragma-once)

# include <concepts>
# include <map>
# include <string>
# include <type_traits>

# include "MapMaster/Tanki/Exception.hpp"

namespace pugi {
class xml_document; class xml_node;
}  // namespace pugi

namespace MapMaster::Tanki {

namespace PropLibrary_detail {
struct PropSprite {
	template <std::floating_point> struct OriginXDefault;
	template <std::floating_point> struct OriginYDefault;
	template <std::floating_point> struct ScaleDefault;
};

template <>
struct PropSprite::OriginXDefault <float> { static constexpr float value = 0.5F; };
template <>
struct PropSprite::OriginXDefault <double> { static constexpr double value = 0.5; };
template <>
// NOLINTNEXTLINE(google-runtime-float)
struct PropSprite::OriginXDefault <long double> { static constexpr double value = 0.5L; };

template <>
struct PropSprite::OriginYDefault <float> { static constexpr float value = 0.5F; };
template <>
struct PropSprite::OriginYDefault <double> { static constexpr double value = 0.5; };
template <>
// NOLINTNEXTLINE(google-runtime-float)
struct PropSprite::OriginYDefault <long double> { static constexpr long double value = 0.5L; };

template <>
struct PropSprite::ScaleDefault <float> { static constexpr float value = 1.0F; };
template <>
struct PropSprite::ScaleDefault <double> { static constexpr double value = 1.0; };
template <>
// NOLINTNEXTLINE(google-runtime-float)
struct PropSprite::ScaleDefault <long double> { static constexpr long double value = 1.0L; };
}  // namespace PropLibrary_detail

// cppcheck-suppress-begin unusedStructMember
class PropLibrary {
public:
	struct Exceptions {
		// NOLINTNEXTLINE(clazy-copyable-polymorphic)
		struct ParsingError : MapMaster::Tanki::Exception {
			ParsingError (const char * path, const char * description)
				: MapMaster::Tanki::Exception ("PropLibrary failed to parse: " + std::string (path) + ". " + description)
				, path (path), description (description)
			{}

			// NOLINTNEXTLINE(cppcoreguidelines-avoid-const-or-ref-data-members)
			const std::string path;
			// NOLINTNEXTLINE(cppcoreguidelines-avoid-const-or-ref-data-members)
			const std::string description;
		};

		// NOLINTNEXTLINE(clazy-copyable-polymorphic)
		struct LibraryXMLParsingError : ParsingError {
			LibraryXMLParsingError (const char * path, const char * description)
				: ParsingError (path, description)
			{}
		};

		// NOLINTNEXTLINE(clazy-copyable-polymorphic)
		struct ImagesXMLParsingError : ParsingError {
			ImagesXMLParsingError (const char * path, const char * description)
				: ParsingError (path, description)
			{}
		};

		// NOLINTNEXTLINE(clazy-copyable-polymorphic)
		struct PropTypeError : MapMaster::Tanki::Exception {
			PropTypeError (
				const char * libraryPath,
				const char * libraryName,
				const char * groupName,
				const char * propName,
				const char * type
			)
				: MapMaster::Tanki::Exception ("PropLibrary unknown prop type '" + std::string (type) + "'.")
				, libraryPath (libraryPath)
				, libraryName (libraryName)
				, groupName (groupName)
				, propName (propName)
				, type (type)
			{}

			std::string libraryPath;
			std::string libraryName;
			std::string groupName;
			std::string propName;
			std::string type;
		};
	};

public:
	struct PropMesh {
		std::string file;
		std::map <std::string, std::string> textures;
	};

	struct PropSprite {
		using OriginType = double;
		using ScaleType = double;

		static_assert (std::is_floating_point_v <OriginType>);
		static_assert (std::is_floating_point_v <ScaleType>);

		template <std::floating_point T>
		using OriginXDefault = PropLibrary_detail::PropSprite::OriginXDefault <T>;
		template <std::floating_point T>
		using OriginYDefault = PropLibrary_detail::PropSprite::OriginYDefault <T>;
		template <std::floating_point T>
		using ScaleDefault = PropLibrary_detail::PropSprite::ScaleDefault <T>;

		OriginType originX = OriginXDefault <OriginType>::value;
		OriginType originY = OriginYDefault <OriginType>::value;
		ScaleType scale = ScaleDefault <ScaleType>::value;

		std::string diffuseFile;
	};

	struct Group {
		std::map <std::string, PropMesh> meshes;
		std::map <std::string, PropSprite> sprites;
	};

public:
	void loadDirectory (const std::string & path);
	void clear ();

	[[nodiscard]] const std::string & name () const;
	[[nodiscard]] const std::map <std::string, std::string> & diffuseMap () const;
	[[nodiscard]] const std::map <std::string, std::string> & alphaMap () const;
	[[nodiscard]] const std::map <std::string, Group> & groups () const;
	[[nodiscard]] const std::string & path () const;

	[[nodiscard]] std::string getActualTextureFileName (const std::string & oldFileName) const;

private:
	void parse (pugi::xml_node libXml, const pugi::xml_document & imgXml);
	void parseImageMap (const pugi::xml_document & imgXml);
	void parseLibrary (pugi::xml_node libXml);
	void parseGroup (pugi::xml_node groupXml);
	void parsePropMesh (pugi::xml_node meshXml, PropMesh & mesh);
	void parsePropSprite (pugi::xml_node spriteXml, PropSprite & sprite);

private:
	struct {
		std::string libraryName;
		std::map <std::string, std::string> diffuseMap;
		std::map <std::string, std::string> alphaMap;
		std::map <std::string, Group> groups;
	} m_xmlData;
	std::string m_path;
};
// cppcheck-suppress-end unusedStructMember

}  // namespace MapMaster::Tanki
