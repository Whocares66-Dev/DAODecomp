// The original translation unit of the object 0x008154A0..0x00815870 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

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

namespace Animation
{
extern const unsigned char g_keySizeByTarget[12];

}

static __forceinline double ReadDoubleAt(Gff4::StructReader *reader, int index, double def)
{
    Gff4::TemplateView view;
    void *field = reader->GetTemplateView(&view)->GetFieldByIndex(index);
    return reader->ReadDouble(field, &def);
}

static __forceinline unsigned GetListCount(Gff4::ListReader *reader)
{
    unsigned *p = *(unsigned *volatile *)&reader->first;
    return p ? *p : 0;
}

#include <stdlib.h>
#include <xmmintrin.h>
#include "Animation/KeyTrack.h"
#include "Quaternion.h"

namespace Animation
{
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
const char *Animation::AnimationTask::GetName()
{
    return "A";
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

// FUNCTION: 0x00815800
void *Animation::ModelAnimation::MakeTrackRef(void *out, void *arg)
{
    Gff4::GenericRef *ref = static_cast<Gff4::GenericRef *>(out);
    if (arg != 0)
    {
        Gff4::StructReader *reader = (Gff4::StructReader *)this;
        unsigned tmp;
        unsigned typeWord = *(unsigned short *)reader->GetFieldTypeWord(&tmp, (Gff4::Field *)arg);
        unsigned raw = reader->GetFieldRawDword((Gff4::Field *)arg);
        ref->block = reinterpret_cast<Block *>(reader->image);
        ref->typeIndex = typeWord;
        ref->imageSize = reader->imageSize;
        ref->a = raw;
        return out;
    }
    ref->block = 0;
    ref->imageSize = 0;
    ref->typeIndex = 0xffffffff;
    ref->a = 0xffffffff;
    return out;
}

namespace
{
static __forceinline unsigned SweepEventCount(Gff4::ListReader *reader)
{
    unsigned *p = static_cast<volatile Gff4::ListReader *>(reader)->first;
    return p ? *p : 0;
}

struct EventLookup
{
    Gff4::StructReader reader;
    Gff4::TemplateView view;
    // VC8 returns this aggregate through the caller's buffer and also returns its address in EAX.
    Gff4::StructReader &GetElement(Gff4::ListReader &list, unsigned index)
    {
        typedef Gff4::StructReader *(Gff4::ListReader::*ReadElement)(Gff4::StructReader *, unsigned);
        return *(list.*reinterpret_cast<ReadElement>(&Gff4::ListReader::GetStructElement))(&reader, index);
    }
};

struct SampledEvent
{
    double time;
    Clip::EventKey key;

    __forceinline void Read(Gff4::ListReader &list, unsigned index)
    {
        EventLookup lookup;
        const Gff4::StructReader &element = lookup.GetElement(list, index);
        key.image = element.image;
        time = 0.0;
        key.imageSize = element.imageSize;
        key.typeIndex = element.typeIndex;
        key.dataPtr = element.dataPtr;
        void *field = key.GetTemplateView(&lookup.view)->GetFieldByIndex(0);
        time = key.ReadDouble(field, &time);
    }

    __forceinline void Emit(unsigned owner, const wchar_t *nodeName)
    {
        AnimEvent *event = new AnimEvent(owner, nodeName, time, key.GetString(), key.GetId());
        Animation::AnimationManager::Get()->AddEvent(event, static_cast<unsigned char>(key.GetTarget()));
    }
};

} // namespace

// Points list at the list a struct field names, or empties it.
static __forceinline void ResolveList(Gff4::ListReader &list, const Gff4::StructReader &reader,
                                      const Gff4::Field *field)
{
    unsigned int raw;
    if (field && (raw = *reinterpret_cast<const unsigned int *>(reader.dataPtr + field->offset)) != ~0u)
    {
        unsigned int type = static_cast<unsigned short>(field->typeWord);
        Gff4::ImageHeader *image = reader.image;
        list.listAddress = reinterpret_cast<unsigned int>(reinterpret_cast<char *>(image) + image->dataBase + raw);
        list.imageAddress = reinterpret_cast<unsigned int>(image);
        list.imageSize = reader.imageSize;
        list.elementType = type;
    }
    else
    {
        list.listAddress = 0;
        list.imageAddress = 0;
        list.imageSize = 0;
        list.elementType = ~0u;
    }
}

static __forceinline Gff4::ListReader ResolveList(const Gff4::StructReader &reader, const Gff4::Field *field)
{
    Gff4::ListReader list;
    unsigned int raw;
    if (field && (raw = *reinterpret_cast<const unsigned int *>(reader.dataPtr + field->offset)) != ~0u)
    {
        Gff4::ImageHeader *image = reader.image;
        list.elementType = static_cast<unsigned short>(field->typeWord);
        list.listAddress = reinterpret_cast<unsigned int>(reinterpret_cast<char *>(image) + image->dataBase + raw);
        list.imageAddress = reinterpret_cast<unsigned int>(image);
        list.imageSize = reader.imageSize;
    }
    else
    {
        list.listAddress = 0;
        list.imageAddress = 0;
        list.imageSize = 0;
        list.elementType = ~0u;
    }
    return list;
}

static __forceinline float ReadFloatField(Gff4::StructReader &reader, unsigned int id, float def)
{
    Gff4::Field *field = reader.GetTemplateView().FindFieldById(id);
    return reader.ReadFloat(field, &def);
}

static __forceinline unsigned char ReadByteField(Gff4::StructReader &reader, unsigned int id, unsigned char def)
{
    unsigned char value = def;
    Gff4::Field *field = reader.GetTemplateView().FindFieldById(id);
    return reader.ReadByte(field, &value);
}

static __forceinline unsigned int ReadDwordField(Gff4::StructReader &reader, unsigned int id, unsigned int def)
{
    Gff4::Field *field = reader.GetTemplateView().FindFieldById(id);
    return reader.ReadDword(field, &def);
}

static __forceinline const wchar_t *ReadStringField(Gff4::StructReader &reader, unsigned int id, const wchar_t *def)
{
    Gff4::Field *field = reader.GetTemplateView().FindFieldById(id);
    return static_cast<const wchar_t *>(reader.ReadStringPtr(field, &def));
}

// From
// src/Animation/0x00815860_Animation_ModelAnimationNode_ModelAnimationNode.cpp
// FUNCTION: 0x00815860
Animation::ModelAnimationNode::ModelAnimationNode()
{
}
