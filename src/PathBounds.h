#pragma once

/**
 * @file
 * @brief Axis-aligned 2D bounds of a `CPath` in document units.
 */

#include "CPath.h"

namespace rigkit {
namespace path {

struct PathBounds {
	float minX = 0.f;
	float minY = 0.f;
	float maxX = 0.f;
	float maxY = 0.f;
	bool empty = true;
};

/** @brief Axis-aligned bounds of one flattened `CPath` stroke. */
PathBounds boundsOfPath(const ecs::CPath& p, float flattenTol = 0.5f);

} // namespace path
} // namespace rigkit
