#pragma once

/**
 * @file
 * @brief Last focused view framing for leaf export (SVG / later G-code).
 * @details Session-only. Not a `.rig` field and not a RigWorks schema. The
 * export leaf creates entity `view.frame`; views that are not running beside
 * that leaf find no entity and `publishViewFrame` is a no-op.
 */

#include <entt/entt.hpp>
#include <vector>

#include "ecs/PropertyReflection.h"

namespace rigkit {

class MEcs;

namespace ecs {

/**
 * @brief Framing of the last focused view window.
 * @details Blur does not clear `active` - Export still sees the window you
 * were in. `Plane` stores the visible world rect with the top edge of the
 * window as `planeMin*` (screen Y-down), including a Y-up bed where
 * `planeMinY` may be greater than `planeMaxY`.
 */
struct CViewFrame {
	enum class Source : int { Camera = 0, Plane = 1 };

	bool active = false;
	Source source = Source::Plane;
	entt::entity sourceEntity{entt::null};
	float viewportW = 0.f;
	float viewportH = 0.f;
	float planeMinX = 0.f;
	float planeMinY = 0.f;
	float planeMaxX = 0.f;
	float planeMaxY = 0.f;

	std::vector<sProp> GetProperties() {
		static constexpr const char* kSourceNames[] = {"Camera", "Plane"};
		return {{0, "Active", EPT_BOOL, &active},
				{1, "Source", EPT_ENUM, reinterpret_cast<int*>(&source), kSourceNames, 2},
				{2, "Viewport W", EPT_FLOAT, &viewportW},
				{3, "Viewport H", EPT_FLOAT, &viewportH},
				{4, "Plane Min X", EPT_FLOAT, &planeMinX},
				{5, "Plane Min Y", EPT_FLOAT, &planeMinY},
				{6, "Plane Max X", EPT_FLOAT, &planeMaxX},
				{7, "Plane Max Y", EPT_FLOAT, &planeMaxY}};
	}
};

} // namespace ecs

/** @brief Entity name the export leaf creates for @ref ecs::CViewFrame. */
inline constexpr const char* kViewFrameEntityName = "view.frame";

/**
 * @brief Copy @p frame onto `view.frame` when that entity exists.
 * @details No-op when the leaf is not registered. Call from a focused view.
 */
void publishViewFrame(MEcs& ecs, const ecs::CViewFrame& frame);

} // namespace rigkit
