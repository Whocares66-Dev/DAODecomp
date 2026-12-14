#pragma once
#include "GraphicsStructures/Object.h"
#include "Animation/AnimationManager.h"

inline double GraphicsStructures::Object::GetFrameDelta()
{
    Animation::AnimationManager *mgr = Animation::AnimationManager::Get();
    return mgr->GetFrameDelta((flags & 0x2000) == 0) * animationSpeed;
}
