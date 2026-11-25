#include "GraphicsStructures/Object.h"
#include "Animation/AnimationTask.h"

// FUNCTION: 0x00549600
void GraphicsStructures::Object::UpdateAnimationNow()
{
    SetFlagBits(0x20);
    Animation::AnimationTask* task = GetAnimationTask();
    task->Execute(0.0f);
    InvalidateDependencies();
}