#pragma once

// Object implements these slots under the names found in its executable vftables.
#include "Graphics/IAnimatable.h"
#include "Graphics/IRenderable.h"
#include "Physics/ISimulatable.h"
#define vfunction1 GetFaceFXActor
#define vfunction3 SetFacialAnimationPlayer
#define vfunction4 MarkDirtyIfShown
#include "FacialAnimation/IFaceAnimatable.h"
#undef vfunction1
#undef vfunction3
#undef vfunction4
