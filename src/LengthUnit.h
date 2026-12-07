#pragma once

/**
 * @file
 * @brief Physical length unit enum and conversions aligned with `rig.spatial.frame.unit`.
 */

#include <cstdint>
#include <cstring>
#include <string>

namespace rigkit {
namespace ecs {

/**
 * @brief Display unit for physical length fields in UI and document preferences.
 * @details Matches the physical print/CAD subset of `CSpatialFrame::unit`
 * (`"mm"`, `"cm"`, `"in"`, `"pt"`). Convert at UI / IO boundaries - keep math
 * in the document's spatial frame unit.
 */
enum class LengthUnit : uint8_t {
	Millimetre = 0,
	Centimetre = 1,
	Inch = 2,
	Point = 3
};

inline constexpr int kLengthUnitCount = 4;

inline constexpr const char* kLengthUnitIds[kLengthUnitCount] = {"mm", "cm", "in", "pt"};
inline constexpr const char* kLengthUnitLabels[kLengthUnitCount] = {"Millimetres", "Centimetres",
																	"Inches", "Points"};

/** @brief Millimetres per display unit (multiply display value to get mm). */
inline float mmPerUnit(LengthUnit u) {
	switch (u) {
	case LengthUnit::Centimetre:
		return 10.f;
	case LengthUnit::Inch:
		return 25.4f;
	case LengthUnit::Point:
		return 25.4f / 72.f;
	case LengthUnit::Millimetre:
	default:
		return 1.f;
	}
}

/**
 * @brief Millimetres per RigWorks `CSpatialFrame::unit` string (`"m"`, `"cm"`, `"mm"`, `"in"`,
 * `"pt"`, `"ft"`). Returns 0 for non-physical units (`"px"`, `"upm"`, unknown).
 */
inline float mmPerUnitName(const char* unit) {
	if (!unit || !unit[0]) {
		return 0.f;
	}
	if (std::strcmp(unit, "mm") == 0) {
		return 1.f;
	}
	if (std::strcmp(unit, "cm") == 0) {
		return 10.f;
	}
	if (std::strcmp(unit, "m") == 0) {
		return 1000.f;
	}
	if (std::strcmp(unit, "in") == 0) {
		return 25.4f;
	}
	if (std::strcmp(unit, "pt") == 0) {
		return 25.4f / 72.f;
	}
	if (std::strcmp(unit, "ft") == 0) {
		return 304.8f;
	}
	return 0.f;
}

/** @brief Short wire / UI label ("mm", "cm", "in", "pt"). */
inline const char* lengthUnitSuffix(LengthUnit u) {
	switch (u) {
	case LengthUnit::Centimetre:
		return "cm";
	case LengthUnit::Inch:
		return "in";
	case LengthUnit::Point:
		return "pt";
	case LengthUnit::Millimetre:
	default:
		return "mm";
	}
}

/** @brief Parse a wire / UI unit string ("mm", "cm", "in", "inch", "pt", "point"). */
inline LengthUnit lengthUnitFromString(const std::string& s,
									   LengthUnit fallback = LengthUnit::Millimetre) {
	if (s == "cm") {
		return LengthUnit::Centimetre;
	}
	if (s == "in" || s == "inch") {
		return LengthUnit::Inch;
	}
	if (s == "pt" || s == "point") {
		return LengthUnit::Point;
	}
	if (s == "mm") {
		return LengthUnit::Millimetre;
	}
	return fallback;
}

inline float mmToDisplay(float mm, LengthUnit u) { return mm / mmPerUnit(u); }

inline float displayToMm(float display, LengthUnit u) { return display * mmPerUnit(u); }

} // namespace ecs
} // namespace rigkit
