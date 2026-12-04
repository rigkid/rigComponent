#pragma once

/**
 * @file
 * @brief Canonical `rig.render.blend` enum, tables, GLSL defines, and `CRenderBlend` POD.
 * @details Single source of truth for blend modes across RigKit (compositor, pixel
 * layers, plot passes, PSD/IDML). Append-only integer ordinals (shader uniforms).
 */

#include <string>
#include <vector>

#include "ecs/PropertyReflection.h"

namespace rigkit {
namespace ecs {

/**
 * @brief `rig.render.blend` modes (Compositing-1 plus add/subtract/disabled).
 * @details Integer values are shader uniforms and serialized ordinals - append only.
 * Hue/Saturation/Color/Luminosity are non-separable (HSL) and cost more on GPU/Pi.
 */
enum class BlendMode : int {
	Normal = 0,
	Multiply = 1,
	Screen = 2,
	Overlay = 3,
	Darken = 4,
	Lighten = 5,
	Add = 6,
	Subtract = 7,
	Difference = 8,
	Exclusion = 9,
	HardLight = 10,
	SoftLight = 11,
	ColorDodge = 12,
	ColorBurn = 13,
	Hue = 14,
	Saturation = 15,
	Color = 16,
	Luminosity = 17,
	Disabled = 18
};

/** @brief Wire names - same order as BlendMode / `rig.render.blend`. */
inline constexpr const char* kBlendModeNames[] = {
	"normal",	"multiply",	  "screen",	   "overlay",	 "darken",	   "lighten",	  "add",
	"subtract", "difference", "exclusion", "hard-light", "soft-light", "color-dodge", "color-burn",
	"hue",		"saturation", "color",	   "luminosity", "disabled"};

/** @brief Human-readable Title Case labels - same order as BlendMode. */
inline constexpr const char* kBlendModeLabels[] = {
	"Normal",	"Multiply",	  "Screen",	   "Overlay",	 "Darken",	   "Lighten",	  "Add",
	"Subtract", "Difference", "Exclusion", "Hard Light", "Soft Light", "Color Dodge", "Color Burn",
	"Hue",		"Saturation", "Color",	   "Luminosity", "Disabled"};

/** @brief GLSL `#define` identifiers - same order as kBlendModeNames. */
inline constexpr const char* kBlendModeGlslNames[] = {
	"BLEND_NORMAL",		 "BLEND_MULTIPLY",	 "BLEND_SCREEN",	 "BLEND_OVERLAY",
	"BLEND_DARKEN",		 "BLEND_LIGHTEN",	 "BLEND_ADD",		 "BLEND_SUBTRACT",
	"BLEND_DIFFERENCE",	 "BLEND_EXCLUSION",	 "BLEND_HARD_LIGHT", "BLEND_SOFT_LIGHT",
	"BLEND_COLOR_DODGE", "BLEND_COLOR_BURN", "BLEND_HUE",		 "BLEND_SATURATION",
	"BLEND_COLOR",		 "BLEND_LUMINOSITY", "BLEND_DISABLED"};

inline constexpr int kBlendModeCount =
	static_cast<int>(sizeof(kBlendModeNames) / sizeof(kBlendModeNames[0]));

static_assert(kBlendModeCount == static_cast<int>(BlendMode::Disabled) + 1);
static_assert(kBlendModeCount ==
			  static_cast<int>(sizeof(kBlendModeLabels) / sizeof(kBlendModeLabels[0])));
static_assert(kBlendModeCount ==
			  static_cast<int>(sizeof(kBlendModeGlslNames) / sizeof(kBlendModeGlslNames[0])));

/** @brief Wire token for @p mode; out-of-range values fall back to `"normal"`. */
inline const char* blendModeToString(BlendMode mode) {
	const int i = static_cast<int>(mode);
	if (i < 0 || i >= kBlendModeCount) {
		return kBlendModeNames[0];
	}
	return kBlendModeNames[i];
}

/** @brief Human-readable label for @p mode; out-of-range values fall back to `"Normal"`. */
inline const char* blendModeLabel(BlendMode mode) {
	const int i = static_cast<int>(mode);
	if (i < 0 || i >= kBlendModeCount) {
		return kBlendModeLabels[0];
	}
	return kBlendModeLabels[i];
}

/** @brief Parse a `rig.render.blend` wire token; unknown tokens map to `BlendMode::Normal`. */
inline BlendMode blendModeFromString(const std::string& name) {
	for (int i = 0; i < kBlendModeCount; ++i) {
		if (name == kBlendModeNames[i]) {
			return static_cast<BlendMode>(i);
		}
	}
	return BlendMode::Normal;
}

/** @brief GLSL `#define` lines for BlendMode ordinals (insert after `#version`). */
inline std::string blendModeGlslDefines() {
	std::string s;
	s.reserve(static_cast<size_t>(kBlendModeCount) * 28u);
	for (int i = 0; i < kBlendModeCount; ++i) {
		s += "#define ";
		s += kBlendModeGlslNames[i];
		s += ' ';
		s += std::to_string(i);
		s += '\n';
	}
	return s;
}

/**
 * @brief Per-entity opacity + blend. Speaks `rig.render.blend`.
 * @details `blendMode` holds a `BlendMode` ordinal (0=normal .. 17=luminosity, 18=disabled).
 */
struct CRenderBlend {
	int blendMode = static_cast<int>(BlendMode::Normal);
	float opacity = 1.f;

	std::vector<sProp> GetProperties() {
		return {{0, "Blend", EPT_ENUM, &blendMode, kBlendModeNames, kBlendModeCount},
				{1, "Opacity", EPT_FLOAT, &opacity}};
	}
};

/** @brief Wire token for an integer `CRenderBlend::blendMode` ordinal. */
inline const char* renderBlendToken(int mode) {
	return blendModeToString(static_cast<BlendMode>(mode));
}

/** @brief Integer `CRenderBlend::blendMode` ordinal for a wire token. */
inline int renderBlendFromToken(const std::string& token) {
	return static_cast<int>(blendModeFromString(token));
}

} // namespace ecs
} // namespace rigkit
