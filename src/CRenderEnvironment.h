#pragma once

#include <entt/entt.hpp>
#include <vector>

#include "ecs/PropertyReflection.h"

namespace rigkit {
namespace ecs {

/**
 * @brief Scene image-based light. Speaks `rig.render.environment`.
 * @details One entity is enough. `hdri` is a `CAssetRef` (lat-long Radiance
 * image). Decode, spherical-harmonic projection, and Split-Sum specular IBL
 * stay in the present pack. Coefficients and GPU maps are a host cache. The
 * asset id is not a property-grid field.
 */
struct CRenderEnvironment {
	enum class ToneMap : int { AgX = 0, Aces = 1, Neutral = 2, None = 3 };

	entt::entity hdri{entt::null};
	float intensity = 1.f;
	/// Yaw of the environment about +Y, degrees.
	float rotation = 0.f;
	bool showBackground = true;
	/// 0 = sharp skybox, 1 = fully prefiltered mip.
	float backgroundBlur = 0.f;
	float backgroundIntensity = 1.f;
	/// Exposure in EV stops applied before tonemap.
	float exposure = 0.f;
	ToneMap toneMap = ToneMap::AgX;
	bool bloom = true;
	float bloomIntensity = 0.15f;
	float bloomThreshold = 1.f;

	std::vector<sProp> GetProperties() {
		static constexpr const char* kToneNames[] = {"AgX", "ACES", "Neutral", "None"};
		return {{0, "Intensity", EPT_FLOAT, &intensity},
				{1, "Rotation", EPT_FLOAT, &rotation},
				{2, "Show background", EPT_BOOL, &showBackground},
				{3, "Background blur", EPT_FLOAT, &backgroundBlur},
				{4, "Background intensity", EPT_FLOAT, &backgroundIntensity},
				{5, "Exposure", EPT_FLOAT, &exposure},
				{6, "Tone map", EPT_ENUM, reinterpret_cast<int*>(&toneMap), kToneNames, 4},
				{7, "Bloom", EPT_BOOL, &bloom},
				{8, "Bloom intensity", EPT_FLOAT, &bloomIntensity},
				{9, "Bloom threshold", EPT_FLOAT, &bloomThreshold}};
	}
};

} // namespace ecs
} // namespace rigkit
