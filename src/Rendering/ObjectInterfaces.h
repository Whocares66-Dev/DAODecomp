#pragma once

// Object implements these slots under the names found in its executable vftables.
#define slot01 vfunction1
#define slot02 GetAnimationTask
#define slot03 UpdateAnimationNow
#define slot04 FindNodeByName
#define slot05 FindAnimationTree
#define slot06 AddAnimationTree
#define slot07 RemoveAnimationTree
#define slot08 PlayAnimationNode
#define slot09 StopAnimationNode
#define slot10 SetAnimationNodeSpeed
#define slot11 SetAnimationScale
#define slot12 SetAnimationScaleVector
#define slot13 GetAnimationScaleVector
#define slot14 SeekAnimationNode
#define slot15 GetAnimationNodeTime
#define slot16 PlayAnimationNodes
#define slot17 StopAnimationNodes
#define slot18 SetAnimationNodeWeight
#define slot19 SetAnimationNodeWeightEased
#define slot20 SetAnimationNodeWeightCurve
#define slot21 GetAnimationNodeWeight
#define slot22 SetAnimationNodeNotifyTime
#define slot23 GetAnimationNodeClipName
#define slot24 RemoveAllAnimationTrees
#define slot25 UpdatePhase
#define slot26 GetCurrentScene
#define slot27 GetClipLength
#define slot28 IsAnimationNodeAdditive
#define slot29 IsAnimationNodeOverride
#define slot30 IsAnimationNodeLooping
#define slot31 vf7C
#define slot32 HasAnimationNode
#define slot33 AddDependent
#define slot34 RemoveDependent
#define slot35 SetApplyAnimationTrees
#define slot36 SetAnimationSpeed
#define slot37 IsVisible
#define slot38 TakeNewOrSwappedFlag
#define slot39 ResetHeadBaseNodeToRest
#define slot40 CountPlayingAnimationEntries
#include "Graphics/IAnimatable.h"
#undef slot01
#undef slot02
#undef slot03
#undef slot04
#undef slot05
#undef slot06
#undef slot07
#undef slot08
#undef slot09
#undef slot10
#undef slot11
#undef slot12
#undef slot13
#undef slot14
#undef slot15
#undef slot16
#undef slot17
#undef slot18
#undef slot19
#undef slot20
#undef slot21
#undef slot22
#undef slot23
#undef slot24
#undef slot25
#undef slot26
#undef slot27
#undef slot28
#undef slot29
#undef slot30
#undef slot31
#undef slot32
#undef slot33
#undef slot34
#undef slot35
#undef slot36
#undef slot37
#undef slot38
#undef slot39
#undef slot40
#include "Graphics/IRenderable.h"
#include "Physics/ISimulatable.h"
#define vfunction1 GetFaceFXActor
#define vfunction3 SetFacialAnimationPlayer
#define vfunction4 MarkDirtyIfShown
#include "FacialAnimation/IFaceAnimatable.h"
#undef vfunction1
#undef vfunction3
#undef vfunction4
