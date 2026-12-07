#pragma once

/**
 * @file
 * @brief Flatten `CPath` curves to polyline samples, then cut or dash them.
 * @details Pure helpers over `ecs::CPath` POD - no GPU upload, no ImGui, no plotter bags.
 */

#include <glm/glm.hpp>
#include <utility>
#include <vector>

#include "CPath.h"

namespace rigkit {
namespace path {

/**
 * @brief Flatten a CPath to polyline samples.
 * @param p Source commands.
 * @param tol Chord error for curves (document units).
 * @details Compound paths (multiple MoveTo) concatenate contours - prefer
 * flattenPathContours when stroking so subpaths are not joined.
 */
std::vector<glm::vec2> flattenPath(const ecs::CPath& p, float tol = 0.25f);

/**
 * @brief Flatten depth offsets in lockstep with flattenPath.
 * @param zOffsets One value per non-Close command anchor. Empty returns empty.
 * @return Parallel to flattenPath output; Z linearly interpolated along each
 * command segment so depth stays stable across flatten tolerances.
 */
std::vector<float> flattenPathWithDepth(const ecs::CPath& p, const std::vector<float>& zOffsets,
										float tol = 0.25f);

/**
 * @brief Flatten a CPath into separate contour polylines (split on MoveTo).
 * @details Use for present/stroke of compound paths (letter holes, etc.).
 */
std::vector<std::vector<glm::vec2>> flattenPathContours(const ecs::CPath& p, float tol = 0.25f);

/** @brief One piece of a polyline after a distance cut, with optional depth. */
struct PolylineSplit {
	std::vector<glm::vec2> pts;
	std::vector<float> z;
	float startMm = 0.f;
	float endMm = 0.f;
};

/**
 * @brief Cut a polyline at arclength distances from the start.
 * @param zOffsets Parallel to @p poly, or empty. Interpolated at each cut.
 * @param distances Unsorted cut points; values outside [0, length] are ignored.
 */
std::vector<PolylineSplit> splitPolylineAtDistances(const std::vector<glm::vec2>& poly,
													 const std::vector<float>& zOffsets,
													 const std::vector<float>& distances);

/**
 * @brief Extract the [startMm, endMm] span of a polyline (interpolated ends).
 */
PolylineSplit extractPolylineSpan(const std::vector<glm::vec2>& poly,
								  const std::vector<float>& zOffsets, float startMm, float endMm);

/**
 * @brief On-spans for a dash pattern along a path of @p pathLen.
 * @details Odd-count patterns repeat doubled. Empty / zero-period yields no spans.
 */
std::vector<std::pair<float, float>> dashOnSpans(float pathLen, const std::vector<float>& pattern,
												 float offset);

} // namespace path
} // namespace rigkit
