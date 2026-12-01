#pragma once

/**
 * @file
 * @brief Creators an artist calls to make entities - `makeRect` and friends.
 * @details NO CODE JUST DATA: creators write POD components only. Present via
 * rigSystems (2D) or rigRender3D (active camera).
 *
 * Every creator comes in two forms. The bare form writes to the ECS bound by
 * setEcs, which registering **rigComponent** already does, so a sketch reads:
 *
 * ```cpp
 * rig::makeRect(40.f, 40.f, 220.f, 170.f, rig::fill(0.2f, 0.56f, 0.96f));
 * ```
 *
 * The form taking an explicit `MEcs&` stays for packs, tools, and tests that
 * target a specific registry.
 */

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>
#include <cstdint>
#include <string>
#include <vector>

#include "ecs/MEcs.h"
#include "CArc.h"
#include "CCamera.h"
#include "CDrawStyle.h"
#include "CEllipse.h"
#include "CGroup.h"
#include "CIndexedAtlas.h"
#include "CLight.h"
#include "CLine.h"
#include "CMesh.h"
#include "COrbitDrive.h"
#include "COrthoView.h"
#include "CPalette.h"
#include "CPath.h"
#include "CPolygon.h"
#include "CRectangle.h"
#include "CRegularPolygon.h"
#include "CRing.h"
#include "CSphere.h"
#include "CStar.h"
#include "CTransform.h"
#include "CUiPanel.h"

namespace rig {

inline rigkit::ecs::CDrawStyle fill(float r, float g, float b, float a = 1.0f) {
	rigkit::ecs::CDrawStyle s;
	s.setFillColor(r, g, b, a);
	s.hasStroke = false;
	return s;
}

inline rigkit::ecs::CDrawStyle stroke(float r, float g, float b, float a = 1.0f,
									  float width = 1.0f) {
	rigkit::ecs::CDrawStyle s;
	s.hasFill = false;
	s.hasStroke = true;
	s.setStrokeColor(r, g, b, a);
	s.strokeWidth = width;
	return s;
}

inline rigkit::ecs::CDrawStyle fillAndStroke(float fr, float fg, float fb, float sr, float sg,
											 float sb, float strokeWidth = 1.0f) {
	rigkit::ecs::CDrawStyle s;
	s.setFillColor(fr, fg, fb, 1.0f);
	s.setStrokeColor(sr, sg, sb, 1.0f);
	s.strokeWidth = strokeWidth;
	s.hasFill = true;
	s.hasStroke = true;
	return s;
}

/**
 * @brief Bind the ECS that the bare creators write to.
 * @details `rigComponent::setup()` binds the host ECS, so apps rarely call this.
 * Pass nullptr to unbind.
 * @see currentEcs
 */
void setEcs(rigkit::MEcs* ecs);

/** @brief ECS the bare creators write to, or nullptr when nothing is bound. */
rigkit::MEcs* currentEcs();

/**
 * @brief Create a rectangle entity (transform + shape + draw style).
 * @param x Top-left x. @param y Top-left y. @param w Width. @param h Height.
 * @return New entity id, or `entt::null` when no ECS is bound.
 */
entt::entity makeRect(float x, float y, float w, float h,
					  const rigkit::ecs::CDrawStyle& style = fill(1, 1, 1),
					  const std::string& name = {});

entt::entity makeRect(rigkit::MEcs& ecs, float x, float y, float w, float h,
					  const rigkit::ecs::CDrawStyle& style = fill(1, 1, 1),
					  const std::string& name = {});

/** @param x Centre x. @param y Centre y. */
entt::entity makeEllipse(float x, float y, float w, float h,
						 const rigkit::ecs::CDrawStyle& style = fill(1, 1, 1),
						 const std::string& name = {});

entt::entity makeEllipse(rigkit::MEcs& ecs, float x, float y, float w, float h,
						 const rigkit::ecs::CDrawStyle& style = fill(1, 1, 1),
						 const std::string& name = {});

/** @param x Centre x. @param y Centre y. */
entt::entity makeCircle(float x, float y, float radius,
						const rigkit::ecs::CDrawStyle& style = fill(1, 1, 1),
						const std::string& name = {});

entt::entity makeCircle(rigkit::MEcs& ecs, float x, float y, float radius,
						const rigkit::ecs::CDrawStyle& style = fill(1, 1, 1),
						const std::string& name = {});

entt::entity makeLine(float x1, float y1, float x2, float y2,
					  const rigkit::ecs::CDrawStyle& style = stroke(1, 1, 1),
					  const std::string& name = {});

entt::entity makeLine(rigkit::MEcs& ecs, float x1, float y1, float x2, float y2,
					  const rigkit::ecs::CDrawStyle& style = stroke(1, 1, 1),
					  const std::string& name = {});

/**
 * @brief Equilateral n-gon entity. @param x Centre x. @param y Centre y.
 * @param radius Centre to vertex. @param rotation Degrees from +X.
 */
entt::entity makeRegularPolygon(float x, float y, float radius, int sides, float rotation = 0.0f,
								const rigkit::ecs::CDrawStyle& style = fill(1, 1, 1),
								const std::string& name = {});

entt::entity makeRegularPolygon(rigkit::MEcs& ecs, float x, float y, float radius, int sides,
								float rotation = 0.0f,
								const rigkit::ecs::CDrawStyle& style = fill(1, 1, 1),
								const std::string& name = {});

/**
 * @brief Star entity. @param x Centre x. @param y Centre y.
 * @param radius Centre to outer point. @param innerRadius Absolute, not a ratio.
 */
entt::entity makeStar(float x, float y, float radius, float innerRadius, int points = 5,
					  float rotation = 0.0f, const rigkit::ecs::CDrawStyle& style = fill(1, 1, 1),
					  const std::string& name = {});

entt::entity makeStar(rigkit::MEcs& ecs, float x, float y, float radius, float innerRadius,
					  int points = 5, float rotation = 0.0f,
					  const rigkit::ecs::CDrawStyle& style = fill(1, 1, 1),
					  const std::string& name = {});

/** @brief Freeform outline from a vertex list (needs three or more points). */
entt::entity makePolygon(std::vector<glm::vec2> points, bool closed = true,
						 const rigkit::ecs::CDrawStyle& style = fill(1, 1, 1),
						 const std::string& name = {});

entt::entity makePolygon(rigkit::MEcs& ecs, std::vector<glm::vec2> points, bool closed = true,
						 const rigkit::ecs::CDrawStyle& style = fill(1, 1, 1),
						 const std::string& name = {});

/**
 * @brief Vector path from command list (`rig.geometry.path`) - true curves.
 * @details Cubics / quads / arcs stay commands; renderers flatten for display
 * only. Points are local; pose lives on the entity's `CTransform`.
 */
entt::entity makePath(rigkit::ecs::CPath path,
					  const rigkit::ecs::CDrawStyle& style = stroke(1, 1, 1),
					  const std::string& name = {});

entt::entity makePath(rigkit::MEcs& ecs, rigkit::ecs::CPath path,
					  const rigkit::ecs::CDrawStyle& style = stroke(1, 1, 1),
					  const std::string& name = {});

/** @brief Circular arc. @param pie Close through the centre. Angles in degrees. */
entt::entity makeArc(float x, float y, float radius, float startAngle, float endAngle,
					 bool pie = false, const rigkit::ecs::CDrawStyle& style = stroke(1, 1, 1),
					 const std::string& name = {});

entt::entity makeArc(rigkit::MEcs& ecs, float x, float y, float radius, float startAngle,
					 float endAngle, bool pie = false,
					 const rigkit::ecs::CDrawStyle& style = stroke(1, 1, 1),
					 const std::string& name = {});

/** @brief Annulus with a real hole, not a stroked ellipse. */
entt::entity makeRing(float x, float y, float outerRadius, float innerRadius,
					  const rigkit::ecs::CDrawStyle& style = fill(1, 1, 1),
					  const std::string& name = {});

entt::entity makeRing(rigkit::MEcs& ecs, float x, float y, float outerRadius, float innerRadius,
					  const rigkit::ecs::CDrawStyle& style = fill(1, 1, 1),
					  const std::string& name = {});

/**
 * @brief Mesh entity from positions (+ optional indices).
 * @details Present path draws triangles or lines per CMesh::Mode.
 * Triangle winding is caller-owned: CCW when viewed along the intended
 * outward normal (same rule as `makeMeshBox` / `makeMeshQuad`).
 */
entt::entity makeMesh(std::vector<glm::vec3> positions, std::vector<uint32_t> indices = {},
					  rigkit::ecs::CMesh::Mode mode = rigkit::ecs::CMesh::Mode::Triangles,
					  const rigkit::ecs::CDrawStyle& style = fill(1, 1, 1),
					  const std::string& name = {});

entt::entity makeMesh(rigkit::MEcs& ecs, std::vector<glm::vec3> positions,
					  std::vector<uint32_t> indices = {},
					  rigkit::ecs::CMesh::Mode mode = rigkit::ecs::CMesh::Mode::Triangles,
					  const rigkit::ecs::CDrawStyle& style = fill(1, 1, 1),
					  const std::string& name = {});

/** @brief Mesh entity from a whole `CMesh` (keeps normals / UVs / face colours). */
entt::entity makeMesh(rigkit::MEcs& ecs, rigkit::ecs::CMesh mesh,
					  const rigkit::ecs::CDrawStyle& style = fill(1, 1, 1),
					  const std::string& name = {});

/** @brief Triangle `a,b,c` in that index order (CCW => outward / +facing normal). */
entt::entity makeMeshTriangle(glm::vec3 a, glm::vec3 b, glm::vec3 c,
							  const rigkit::ecs::CDrawStyle& style = fill(1, 1, 1),
							  const std::string& name = {});

entt::entity makeMeshTriangle(rigkit::MEcs& ecs, glm::vec3 a, glm::vec3 b, glm::vec3 c,
							  const rigkit::ecs::CDrawStyle& style = fill(1, 1, 1),
							  const std::string& name = {});

/** @brief Axis-aligned quad on z = 0 (CCW in XY => +Z normal). */
entt::entity makeMeshQuad(float x, float y, float w, float h,
						  const rigkit::ecs::CDrawStyle& style = fill(1, 1, 1),
						  const std::string& name = {});

entt::entity makeMeshQuad(rigkit::MEcs& ecs, float x, float y, float w, float h,
						  const rigkit::ecs::CDrawStyle& style = fill(1, 1, 1),
						  const std::string& name = {});

/** @brief Axis-aligned box at origin (size = full extents). Faces CCW from outside. */
entt::entity makeMeshBox(float size = 1.0f, const rigkit::ecs::CDrawStyle& style = fill(1, 1, 1),
						 const std::string& name = {});

entt::entity makeMeshBox(rigkit::MEcs& ecs, float size = 1.0f,
						 const rigkit::ecs::CDrawStyle& style = fill(1, 1, 1),
						 const std::string& name = {});

/**
 * @brief XZ line grid (construction plane). Skipped by triangle pick.
 * @param half Cells from origin to each edge. @param y Plane height.
 */
entt::entity makeMeshGrid(int half = 6, float y = 0.f,
						  const rigkit::ecs::CDrawStyle& style = fill(0.32f, 0.34f, 0.38f),
						  const std::string& name = {});

entt::entity makeMeshGrid(rigkit::MEcs& ecs, int half = 6, float y = 0.f,
						  const rigkit::ecs::CDrawStyle& style = fill(0.32f, 0.34f, 0.38f),
						  const std::string& name = {});

/**
 * @brief Icosphere entity (`CSphere`), radius / subdivisions stay live data.
 * @details Present rebuilds triangles from `CSphere` each frame - same parametric
 * deal as `makeRegularPolygon` / `makeStar`, just in 3D. Want per-face colors or a
 * one-off hand-authored form instead? Build a `CMesh` directly (see `makeMesh`).
 */
entt::entity makeSphere(float radius = 1.0f, int subdivisions = 1,
						const rigkit::ecs::CDrawStyle& style = fill(1, 1, 1),
						const std::string& name = {});

entt::entity makeSphere(rigkit::MEcs& ecs, float radius = 1.0f, int subdivisions = 1,
						const rigkit::ecs::CDrawStyle& style = fill(1, 1, 1),
						const std::string& name = {});

/**
 * @brief Aim a transform at a world point (writes position + rotation quat).
 * @details Builds camera-to-world from `inverse(lookAt)` so `CCamera::viewMatrix`
 * (inverse world) matches the usual OpenGL eye. Syncs euler cache.
 */
inline void lookAt(rigkit::ecs::CTransform& xf, const glm::vec3& eye, const glm::vec3& target,
				   const glm::vec3& up = {0.f, 1.f, 0.f}) {
	xf.position = eye;
	const glm::mat4 view = glm::lookAt(eye, target, up);
	const glm::mat4 world = glm::inverse(view);
	xf.setRotationQuat(glm::normalize(glm::quat_cast(glm::mat3(world))));
}

/**
 * @brief Aim a transform for a locked ortho face (Y-up).
 * @details Top looks down -Y with +X right. Left / Right keep world +Y up.
 */
inline void poseOrthoView(rigkit::ecs::CTransform& xf, const rigkit::ecs::COrthoView& view,
						  float distance) {
	const float d = distance > 0.5f ? distance : 0.5f;
	glm::vec3 eye = view.target;
	glm::vec3 up{0.f, 1.f, 0.f};
	switch (view.face) {
	case rigkit::ecs::COrthoView::Face::Top:
		eye += glm::vec3{0.f, d, 0.f};
		up = {0.f, 0.f, -1.f};
		break;
	case rigkit::ecs::COrthoView::Face::Bottom:
		eye += glm::vec3{0.f, -d, 0.f};
		up = {0.f, 0.f, 1.f};
		break;
	case rigkit::ecs::COrthoView::Face::Left:
		eye += glm::vec3{-d, 0.f, 0.f};
		break;
	case rigkit::ecs::COrthoView::Face::Right:
		eye += glm::vec3{d, 0.f, 0.f};
		break;
	}
	lookAt(xf, eye, view.target, up);
}

/**
 * @brief Camera entity (`CTransform` + `CCamera`).
 * @details Present via `rigRender3D` when `CCamera::active`. Pose is transform.
 */
entt::entity makeCamera(glm::vec3 position, bool active = true, const std::string& name = {});

entt::entity makeCamera(rigkit::MEcs& ecs, glm::vec3 position, bool active = true,
						const std::string& name = {});

/**
 * @brief Active camera with `COrbitDrive`, posed at yaw 0 looking at `target`.
 * @details Writes `CTransform` + `CCamera` + `COrbitDrive`. Auto-orbit starts
 * off (`enabled` false); set it true for a show-mode spin. `SOrbitDrive` yaws
 * when enabled. Mouse orbit / pan / dolly: `rig::orbitNavigate` in rigSystems.
 * @param pitch Radians; ~0.36 is a slight downward look.
 */
entt::entity makeOrbitCamera(glm::vec3 target = {0.f, 0.f, 0.f}, float radius = 5.6f,
							 float pitch = 0.36f, bool active = true, const std::string& name = {});

entt::entity makeOrbitCamera(rigkit::MEcs& ecs, glm::vec3 target = {0.f, 0.f, 0.f},
							 float radius = 5.6f, float pitch = 0.36f, bool active = true,
							 const std::string& name = {});

/**
 * @brief Inactive ortho camera locked to a face (`COrthoView` + `CCamera`).
 * @details `CCamera::active` stays false so `rigRender3D` keeps the main bed.
 * Open a dockable panel with `rigkit::openOrthoView` / `OrthoViewWindow`.
 */
entt::entity makeOrthoCamera(rigkit::ecs::COrthoView::Face face, glm::vec3 target = {0.f, 0.f, 0.f},
							 float orthoHeight = 4.f, const std::string& name = {});

entt::entity makeOrthoCamera(rigkit::MEcs& ecs, rigkit::ecs::COrthoView::Face face,
							 glm::vec3 target = {0.f, 0.f, 0.f}, float orthoHeight = 4.f,
							 const std::string& name = {});

/**
 * @brief Light entity (`CTransform` + `CLight`).
 * @details Directional: shines along local -Z. Point: emits from transform position.
 */
entt::entity makeLight(glm::vec3 position,
					   rigkit::ecs::CLight::Type type = rigkit::ecs::CLight::Type::Directional,
					   const std::string& name = {});

entt::entity makeLight(rigkit::MEcs& ecs, glm::vec3 position,
					   rigkit::ecs::CLight::Type type = rigkit::ecs::CLight::Type::Directional,
					   const std::string& name = {});

/** @brief Scene palette entity (`CPalette`). Default = `CPalette::default16()`. */
entt::entity makePalette(rigkit::ecs::CPalette palette = rigkit::ecs::CPalette::default16(),
						 const std::string& name = {});

entt::entity makePalette(rigkit::MEcs& ecs,
						 rigkit::ecs::CPalette palette = rigkit::ecs::CPalette::default16(),
						 const std::string& name = {});

/** @brief Indexed atlas entity (`CIndexedAtlas`). Default 128x128 filled with index 0. */
entt::entity makeIndexedAtlas(int width = 128, int height = 128, uint8_t fillIndex = 0,
							  const std::string& name = {});

entt::entity makeIndexedAtlas(rigkit::MEcs& ecs, int width = 128, int height = 128,
							  uint8_t fillIndex = 0, const std::string& name = {});

/** @brief Scene group root (`CTransform` + `CGroup`). Children use `CRelationship::parent`. */
entt::entity makeGroup(glm::vec3 position = {0, 0, 0}, const std::string& name = {});

entt::entity makeGroup(rigkit::MEcs& ecs, glm::vec3 position = {0, 0, 0},
					   const std::string& name = {});

/**
 * @brief Parent one entity to another (`CRelationship`).
 * @details Child keeps its local TRS; `SHierarchy` folds parent world before Draw.
 */
void parentTo(entt::entity child, entt::entity parent);

void parentTo(rigkit::MEcs& ecs, entt::entity child, entt::entity parent);

/**
 * @brief Mark an entity selected (`CSelection`).
 * @details The present path strokes a bounds overlay around selected entities.
 */
void select(entt::entity entity, bool selected = true);

void select(rigkit::MEcs& ecs, entt::entity entity, bool selected = true);

/**
 * @brief Portable tool or HUD surface (`CUiPanel`).
 * @details **rigImGui** presents visible panels. `surface` is `CUiPanel::Surface`.
 */
entt::entity makeUiPanel(
	const std::string& role = {},
	rigkit::ecs::CUiPanel::Surface surface = rigkit::ecs::CUiPanel::Surface::Tool,
	const std::string& name = {});

entt::entity makeUiPanel(
	rigkit::MEcs& ecs, const std::string& role = {},
	rigkit::ecs::CUiPanel::Surface surface = rigkit::ecs::CUiPanel::Surface::Tool,
	const std::string& name = {});

/** @brief Section inside a panel (`CUiGroup`). */
entt::entity makeUiGroup(
	entt::entity panel, int order = 0,
	rigkit::ecs::CUiGroup::Orientation orientation = rigkit::ecs::CUiGroup::Orientation::Vertical,
	const std::string& name = {});

entt::entity makeUiGroup(
	rigkit::MEcs& ecs, entt::entity panel, int order = 0,
	rigkit::ecs::CUiGroup::Orientation orientation = rigkit::ecs::CUiGroup::Orientation::Vertical,
	const std::string& name = {});

/**
 * @brief Control bound to one field on `target` (`CUiControl`).
 * @details `propertyKey` matches `GetProperties` / dotted aliases (`position.y`).
 */
entt::entity makeUiControl(
	entt::entity panel, entt::entity target, const std::string& propertyKey, int order = 0,
	rigkit::ecs::CUiControl::Widget widget = rigkit::ecs::CUiControl::Widget::Auto,
	const std::string& name = {});

entt::entity makeUiControl(
	rigkit::MEcs& ecs, entt::entity panel, entt::entity target, const std::string& propertyKey,
	int order = 0, rigkit::ecs::CUiControl::Widget widget = rigkit::ecs::CUiControl::Widget::Auto,
	const std::string& name = {});

/**
 * @brief Command button on a panel (`CUiAction`).
 * @details Fires `SEvent` ids from `IApp::registerUIActions`. Unknown ids stay hidden.
 */
entt::entity makeUiAction(entt::entity panel, const std::string& actionId, int order = 0,
						  const std::string& name = {});

entt::entity makeUiAction(rigkit::MEcs& ecs, entt::entity panel, const std::string& actionId,
						  int order = 0, const std::string& name = {});

} // namespace rig
