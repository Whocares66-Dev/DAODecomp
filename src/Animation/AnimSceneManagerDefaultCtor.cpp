#include "PCH/AnimationPCH.h"
#include "Multithreading/ThreadManager.h"
#define DAO_ANIM_SCENE_BASE_DTOR_NOTHROW
#include "Animation/AnimSceneManagerDefault.h"
#undef DAO_ANIM_SCENE_BASE_DTOR_NOTHROW

// From
// src/Animation/0x0046C520_Animation_AnimSceneManagerDefault_AnimSceneManagerDefault.cpp
// FUNCTION: 0x0046C520
Animation::AnimSceneManagerDefault::AnimSceneManagerDefault(void *param_1) : Graphics::ISceneSubManager(0, param_1)
{
}

// From
// src/Animation/0x0046C580_Animation_AnimSceneManagerDefault_AnimSceneManagerDefault.cpp
// FUNCTION: 0x0046C580
Animation::AnimSceneManagerDefault::~AnimSceneManagerDefault()
{
}
