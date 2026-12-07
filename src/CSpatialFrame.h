#pragma once

#include <glm/glm.hpp>
#include <cmath>
#include <string>
#include <vector>
#include "ecs/PropertyReflection.h"

namespace rigkit {
namespace ecs {

/**
 * @brief Coordinate frame and base length unit for a spatial root.
 * @details Speaks `rig.spatial.frame`. Lives only on an unparented spatial root
 * entity and applies to that root and all of its descendants. No silent defaults:
 * every field has an explicit value on the wire.
 *
 * In 2D (`space == kSpace2D`), `right` and `up` lie in the XY plane and are
 * orthogonal; `forward` and `handedness` are unused. In 3D (`space == kSpace3D`),
 * `up`, `forward`, and `handedness` fix the basis (`right = cross(forward, up)`
 * for right-handed, `cross(up, forward)` for left-handed); `right` is unused.
 */
struct CSpatialFrame {
	static constexpr int kSpace2D = 0;
	static constexpr int kSpace3D = 1;
	static constexpr int kSpaceCount = 2;

	static constexpr const char* kSpaceIds[kSpaceCount] = {"2d", "3d"};
	static constexpr const char* kSpaceLabels[kSpaceCount] = {"2D", "3D"};

	static constexpr int kAxisPosX = 0;
	static constexpr int kAxisNegX = 1;
	static constexpr int kAxisPosY = 2;
	static constexpr int kAxisNegY = 3;
	static constexpr int kAxisPosZ = 4;
	static constexpr int kAxisNegZ = 5;
	static constexpr int kAxisCount = 6;

	static constexpr const char* kAxisIds[kAxisCount] = {"+x", "-x", "+y", "-y", "+z", "-z"};
	static constexpr const char* kAxisLabels[kAxisCount] = {"+X", "-X", "+Y", "-Y", "+Z", "-Z"};

	static constexpr int kHandedRight = 0;
	static constexpr int kHandedLeft = 1;
	static constexpr int kHandedCount = 2;

	static constexpr const char* kHandedIds[kHandedCount] = {"right", "left"};
	static constexpr const char* kHandedLabels[kHandedCount] = {"Right", "Left"};

	static constexpr int kFrontCcw = 0;
	static constexpr int kFrontCw = 1;
	static constexpr int kFrontCount = 2;

	static constexpr const char* kFrontIds[kFrontCount] = {"ccw", "cw"};
	static constexpr const char* kFrontLabels[kFrontCount] = {"CCW", "CW"};

	int space = kSpace3D;
	std::string unit = "m"; // m | cm | mm | in | pt | ft | px | upm
	int up = kAxisPosY;
	int right = kAxisPosX;		   ///< Used when space == kSpace2D
	int forward = kAxisNegZ;	   ///< Used when space == kSpace3D
	int handedness = kHandedRight; ///< Used when space == kSpace3D
	int frontFace = kFrontCcw;

	static CSpatialFrame native3D(const std::string& unitName = "m") {
		CSpatialFrame f;
		f.space = kSpace3D;
		f.unit = unitName;
		f.up = kAxisPosY;
		f.forward = kAxisNegZ;
		f.handedness = kHandedRight;
		f.frontFace = kFrontCcw;
		return f;
	}

	static CSpatialFrame native2D(const std::string& unitName = "px") {
		CSpatialFrame f;
		f.space = kSpace2D;
		f.unit = unitName;
		f.right = kAxisPosX;
		f.up = kAxisNegY;
		f.frontFace = kFrontCw;
		return f;
	}

	static CSpatialFrame pdf2D(const std::string& unitName = "pt") {
		CSpatialFrame f;
		f.space = kSpace2D;
		f.unit = unitName;
		f.right = kAxisPosX;
		f.up = kAxisPosY;
		f.frontFace = kFrontCcw;
		return f;
	}

	static CSpatialFrame blender3D() {
		CSpatialFrame f;
		f.space = kSpace3D;
		f.unit = "m";
		f.up = kAxisPosZ;
		f.forward = kAxisPosY;
		f.handedness = kHandedRight;
		f.frontFace = kFrontCcw;
		return f;
	}

	static CSpatialFrame unreal3D() {
		CSpatialFrame f;
		f.space = kSpace3D;
		f.unit = "cm";
		f.up = kAxisPosZ;
		f.forward = kAxisPosX;
		f.handedness = kHandedLeft;
		f.frontFace = kFrontCw;
		return f;
	}

	static const char* spaceToId(int v) {
		return (v >= 0 && v < kSpaceCount) ? kSpaceIds[v] : kSpaceIds[kSpace3D];
	}
	static int spaceFromId(const std::string& id) {
		for (int i = 0; i < kSpaceCount; ++i) {
			if (id == kSpaceIds[i]) {
				return i;
			}
		}
		return kSpace3D;
	}

	static const char* axisToId(int v) {
		return (v >= 0 && v < kAxisCount) ? kAxisIds[v] : kAxisIds[kAxisPosY];
	}
	static int axisFromId(const std::string& id) {
		for (int i = 0; i < kAxisCount; ++i) {
			if (id == kAxisIds[i]) {
				return i;
			}
		}
		return kAxisPosY;
	}

	static const char* handedToId(int v) {
		return (v >= 0 && v < kHandedCount) ? kHandedIds[v] : kHandedIds[kHandedRight];
	}
	static int handedFromId(const std::string& id) {
		for (int i = 0; i < kHandedCount; ++i) {
			if (id == kHandedIds[i]) {
				return i;
			}
		}
		return kHandedRight;
	}

	static const char* frontToId(int v) {
		return (v >= 0 && v < kFrontCount) ? kFrontIds[v] : kFrontIds[kFrontCcw];
	}
	static int frontFromId(const std::string& id) {
		for (int i = 0; i < kFrontCount; ++i) {
			if (id == kFrontIds[i]) {
				return i;
			}
		}
		return kFrontCcw;
	}

	static glm::vec3 axisToVec3(int axis) {
		switch (axis) {
		case kAxisPosX:
			return {1.f, 0.f, 0.f};
		case kAxisNegX:
			return {-1.f, 0.f, 0.f};
		case kAxisPosY:
			return {0.f, 1.f, 0.f};
		case kAxisNegY:
			return {0.f, -1.f, 0.f};
		case kAxisPosZ:
			return {0.f, 0.f, 1.f};
		case kAxisNegZ:
			return {0.f, 0.f, -1.f};
		default:
			return {0.f, 1.f, 0.f};
		}
	}

	bool isValid() const {
		if (space == kSpace2D) {
			if (right < kAxisPosX || right > kAxisNegY || up < kAxisPosX || up > kAxisNegY) {
				return false;
			}
			return std::fabs(glm::dot(axisToVec3(right), axisToVec3(up))) < 0.5f;
		}
		if (up < 0 || up >= kAxisCount || forward < 0 || forward >= kAxisCount) {
			return false;
		}
		return std::fabs(glm::dot(axisToVec3(up), axisToVec3(forward))) < 0.5f;
	}

	/**
	 * @brief True when +Y runs screen-up in a 2D or top-down XY plan view.
	 * @details 2D frames use `up == +y` (PDF, 2D CAD, UFO fonts) vs `up == -y`
	 * (screen, SVG, IDML). 3D Z-up frames with `forward == +y` (CNC bed) also
	 * present +Y screen-up in plan view.
	 */
	bool screenYUp() const {
		if (space == kSpace2D) {
			return up == kAxisPosY;
		}
		return up == kAxisPosZ && forward == kAxisPosY;
	}

	bool sameAxesAndWinding(const CSpatialFrame& o) const {
		if (space != o.space || up != o.up || frontFace != o.frontFace) {
			return false;
		}
		if (space == kSpace2D) {
			return right == o.right;
		}
		return forward == o.forward && handedness == o.handedness;
	}

	bool operator==(const CSpatialFrame& o) const {
		return sameAxesAndWinding(o) && unit == o.unit;
	}
	bool operator!=(const CSpatialFrame& o) const { return !(*this == o); }

	std::vector<sProp> GetProperties() {
		return {{0, "Space", EPT_ENUM, &space, kSpaceLabels, kSpaceCount},
				{1, "Unit", EPT_STRING, &unit},
				{2, "Up", EPT_ENUM, &up, kAxisLabels, kAxisCount},
				{3, "Right (2D)", EPT_ENUM, &right, kAxisLabels, 4},
				{4, "Forward (3D)", EPT_ENUM, &forward, kAxisLabels, kAxisCount},
				{5, "Handedness", EPT_ENUM, &handedness, kHandedLabels, kHandedCount},
				{6, "Front Face", EPT_ENUM, &frontFace, kFrontLabels, kFrontCount}};
	}
};

} // namespace ecs
} // namespace rigkit
