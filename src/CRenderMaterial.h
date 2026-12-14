#pragma once

#include <entt/entt.hpp>
#include <glm/glm.hpp>
#include <vector>

#include "ecs/PropertyReflection.h"

namespace rigkit {
namespace ecs {

/**
 * @brief Shading parameters for a mesh. Speaks `rig.render.material`.
 * @details Compose on the same entity as `CMesh` or `CSphere`. Absent means the
 * Lambert present (face color, palette, or `CDrawStyle` fill). Map fields are
 * entities with `CAssetRef` (image). GPU programs stay in the present pack.
 * Map ids are not property-grid fields; scalars and enums are.
 */
struct CRenderMaterial {
	enum class AlphaMode : int { Opaque = 0, Mask = 1, Blend = 2 };

	float albedoR = 1.f;
	float albedoG = 1.f;
	float albedoB = 1.f;
	entt::entity albedoMap{entt::null};
	float metallic = 0.f;
	float roughness = 1.f;
	float emissiveR = 0.f;
	float emissiveG = 0.f;
	float emissiveB = 0.f;
	float emissiveStrength = 1.f;
	entt::entity emissiveMap{entt::null};
	entt::entity normalMap{entt::null};
	float normalScale = 1.f;
	/// glTF metallic-roughness texture (G = roughness, B = metallic).
	entt::entity metallicRoughnessMap{entt::null};
	entt::entity occlusionMap{entt::null};
	float occlusionStrength = 1.f;
	float alpha = 1.f;
	AlphaMode alphaMode = AlphaMode::Opaque;
	float alphaCutoff = 0.5f;
	bool doubleSided = false;
	/// Dielectric index of refraction; F0 = ((ior-1)/(ior+1))^2 when metallic is 0.
	float ior = 1.5f;
	float clearcoat = 0.f;
	float clearcoatRoughness = 0.f;

	glm::vec3 albedo() const { return {albedoR, albedoG, albedoB}; }
	glm::vec3 emissive() const { return {emissiveR, emissiveG, emissiveB}; }

	std::vector<sProp> GetProperties() {
		static constexpr const char* kAlphaNames[] = {"Opaque", "Mask", "Blend"};
		return {{0, "Albedo R", EPT_FLOAT, &albedoR},
				{1, "Albedo G", EPT_FLOAT, &albedoG},
				{2, "Albedo B", EPT_FLOAT, &albedoB},
				{3, "Metallic", EPT_FLOAT, &metallic},
				{4, "Roughness", EPT_FLOAT, &roughness},
				{5, "Emissive R", EPT_FLOAT, &emissiveR},
				{6, "Emissive G", EPT_FLOAT, &emissiveG},
				{7, "Emissive B", EPT_FLOAT, &emissiveB},
				{8, "Emissive strength", EPT_FLOAT, &emissiveStrength},
				{9, "Normal scale", EPT_FLOAT, &normalScale},
				{10, "Occlusion strength", EPT_FLOAT, &occlusionStrength},
				{11, "Alpha", EPT_FLOAT, &alpha},
				{12, "Alpha mode", EPT_ENUM, reinterpret_cast<int*>(&alphaMode), kAlphaNames, 3},
				{13, "Alpha cutoff", EPT_FLOAT, &alphaCutoff},
				{14, "Double sided", EPT_BOOL, &doubleSided},
				{15, "IOR", EPT_FLOAT, &ior},
				{16, "Clearcoat", EPT_FLOAT, &clearcoat},
				{17, "Clearcoat roughness", EPT_FLOAT, &clearcoatRoughness}};
	}
};

} // namespace ecs
} // namespace rigkit
