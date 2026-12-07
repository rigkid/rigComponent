#include "PathBounds.h"

#include "PathFlatten.h"

#include <algorithm>
#include <limits>

namespace rigkit {
namespace path {

PathBounds boundsOfPath(const ecs::CPath& p, float flattenTol) {
	PathBounds b;
	float minX = std::numeric_limits<float>::max();
	float minY = std::numeric_limits<float>::max();
	float maxX = -std::numeric_limits<float>::max();
	float maxY = -std::numeric_limits<float>::max();
	bool any = false;
	const auto poly = flattenPath(p, flattenTol);
	for (const auto& pt : poly) {
		minX = std::min(minX, pt.x);
		minY = std::min(minY, pt.y);
		maxX = std::max(maxX, pt.x);
		maxY = std::max(maxY, pt.y);
		any = true;
	}
	if (!any) {
		return b;
	}
	b.minX = minX;
	b.minY = minY;
	b.maxX = maxX;
	b.maxY = maxY;
	b.empty = false;
	return b;
}

} // namespace path
} // namespace rigkit
