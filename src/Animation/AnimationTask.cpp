// The original translation unit of the object 0x008154A0..0x00815800 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Animation/AnimationManager.h"
#include "Animation/AnimationTask.h"
#include "GraphicsStructures/Object.h"
#include "Animation/ModelAnimation.h"
#include "Animation/ModelAnimationNode.h"
#include "Clip.h"
#include "ECBase/ECDynArray.h"
#include "Gff4/Field.h"
#include "Gff4/FieldIds.h"
#include "Gff4/GenericRef.h"
#include "Gff4/ImageView.h"
#include "Gff4/StructReader.h"
#include "Gff4/TemplateView.h"
#include "GraphicsStructures/ExportValue.h"
#include "MovementAnimController.h"
#include <wchar.h>
#include <stdlib.h>
#include <xmmintrin.h>
#include "Animation/KeyTrack.h"
#include "Quaternion.h"

namespace Animation
{
extern const unsigned char g_keySizeByTarget[12];

void __cdecl DecodeRotation32(unsigned int packed, float *out);

void __cdecl DecodeRotation48(unsigned short *packed, float *out);

void __cdecl DecodeRotation64(unsigned int low, unsigned int high, float *out);

typedef Animation::KeyTrack KeyTrack;

} // namespace Animation

// From src/Animation/0x008154A0_Animation_AnimationTask_AnimationTask.cpp
// FUNCTION: 0x008154A0
Animation::AnimationTask::AnimationTask(void *object) : Multithreading::Task(0)
{
    this->object = (GraphicsStructures::Object *)object;
}

// From src/Animation/0x008154C0_Animation_AnimationTask_GetName.cpp
// FUNCTION: 0x008154C0
const wchar_t *Animation::AnimationTask::GetName()
{
    return L"AnimationTask";
}

// From src/Animation/0x008154D0_Animation_AnimationTask_Execute.cpp
// FUNCTION: 0x008154D0
int Animation::AnimationTask::Execute(float unused)
{
    GraphicsStructures::Object *o = this->object;
    ::Animation::AnimationManager *mgr = ::Animation::AnimationManager::Get();

    double dt = mgr->GetFrameDelta((o->flags & 0x2000) == 0) * o->animationSpeed;
    this->object->UpdatePhase(dt, 0x100);
    this->object->UpdatePhase(dt, 1);
    if (this->object->IsVisible() || this->object->TakeNewOrSwappedFlag())
    {
        this->object->UpdatePhase(dt, 0x10000);
        this->object->UpdatePhase(dt, 0x10);
        this->object->UpdatePhase(dt, 0x1000);
    }
    this->object->UpdatePhase(dt, 0);
    return 3;
}

// Points list at the list a struct field names, or empties it.
