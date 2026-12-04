#include "CViewFrame.h"

#include "ecs/MEcs.h"

namespace rigkit {

void publishViewFrame(MEcs& ecs, const ecs::CViewFrame& frame) {
	const entt::entity e = ecs.findEntity(kViewFrameEntityName);
	if (e == entt::null || !ecs.hasComponent<ecs::CViewFrame>(e)) {
		return;
	}
	ecs.getComponent<ecs::CViewFrame>(e) = frame;
}

} // namespace rigkit
