#pragma once

#include <cstdint>
#include <glm/glm.hpp>
#include <vector>

#include "ecs/PropertyReflection.h"

namespace rigkit {
namespace ecs {

/**
 * @brief Portable POD describing an offscreen render target for any view entity.
 * @details Attach to any camera (`CCamera`), orthographic view (`COrthoView`),
 * 2D canvas (`CCanvas`), or procedural view entity so `SViewTargetPresent`
 * (`rigRendering`) renders it to a backend `TargetHandle` and publishes its
 * resolved color (and optional depth) `TextureHandle` in `ViewTextureRegistry`.
 *
 * No GPU handles live here. `width == 0 || height == 0` follows the attached
 * Viewer size (or the host framebuffer for the primary view).
 */
struct CViewTarget {
	/// When false, no offscreen target is allocated or rendered.
	bool enabled = true;
	/// Explicit pixel dimensions (0 = auto-size from Viewer or framebuffer).
	int width = 0;
	int height = 0;
	/// MSAA sample count (1 = single-sample, Pi-safe default; 2/4 when supported).
	int samples = 1;
	/// Allocate a depth attachment (true for 3D cameras; false for pure 2D).
	bool depth = true;
	/// Request sampleable depth texture (`targetDepth`) when backend supports it.
	bool sampleableDepth = false;
	/// Use floating-point color (`RGBA16F`) when supported; default `RGBA8` is Pi-safe.
	bool hdr = false;
	/// Allow an attached Viewer panel to drive `width` / `height` on resize.
	bool autoResize = true;
	/// Render every frame even when no Viewer or consumer explicitly demanded it.
	bool alwaysRender = false;
	/// Clear color (RGBA, 0..1). Alpha 0 allows compositing over another view.
	glm::vec4 clearRgba{0.0f, 0.0f, 0.0f, 0.0f};
	/// Scene layer bitmask rendered into this view (`0xFFFFFFFF` = all layers).
	uint32_t layerMask = 0xFFFFFFFFu;

	std::vector<sProp> GetProperties() {
		return {
			{1, "Enabled", EPT_BOOL, &enabled},
			{2, "Width", EPT_INT, &width},
			{3, "Height", EPT_INT, &height},
			{4, "Samples", EPT_INT, &samples},
			{5, "Depth", EPT_BOOL, &depth},
			{6, "Sampleable Depth", EPT_BOOL, &sampleableDepth},
			{7, "HDR", EPT_BOOL, &hdr},
			{8, "Auto Resize", EPT_BOOL, &autoResize},
			{9, "Always Render", EPT_BOOL, &alwaysRender},
			{10, "Clear Color", EPT_COLOR, &clearRgba},
		};
	}
};

} // namespace ecs
} // namespace rigkit
