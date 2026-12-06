// The original translation unit of the object 0x00815800..0x008169F0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/AnimationPCH.h"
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

#include "AnimEvent.h"

namespace Animation
{
extern const unsigned char g_keySizeByTarget[12] = {0x00, 0x12, 0x06, 0x08, 0x0A, 0x00,
                                                    0x0E, 0x12, 0x06, 0x06, 0x12, 0x00};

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

#include "MapWithDescriptor.h"
#include "LocString.h"
#include "AnimationEvent.h"
#include "Animation/AnimationTree.h"
#include "Animation/AnimationTreeBuilder.h"
#include "Multithreading/ScopedLock.h"
#include "Resources.h"
#include "XMLParser2/IXMLParser.h"
#include <new>
#include "Gff4/ListReader.h"
#include <string.h>
#include "Multithreading/SynchSafePointerList.h"

namespace XMLParser2
{
IXMLParser *__cdecl CreateXMLParser(void *buffer, unsigned int length);

void __cdecl DestroyXMLParser(IXMLParser *parser);

} // namespace XMLParser2

extern const unsigned int DAT_00AF046C;

template __declspec(noinline) std::pair<std::list<void *>::iterator, bool>::pair();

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

// Points list at the list a struct field names, or empties it.

// From
// src/Animation/0x00815860_Animation_ModelAnimationNode_ModelAnimationNode.cpp
// FUNCTION: 0x00815860
Animation::ModelAnimationNode::ModelAnimationNode()
{
}

// FUNCTION: 0x00815870 Graphics::IMemoryFootprint::~IMemoryFootprint

// Globals the exe builds at start-up: named by address, no code of ours reads them yet. Where a line says so, the unit
// is not proven. reads them yet.
extern MapWithDescriptor DAT_00c38f74;

extern MapWithDescriptor DAT_00c38fac;

extern MapWithDescriptor DAT_00c38fe4;

extern MapWithDescriptor DAT_00c3901c;

// FUNCTION: 0x008158E0
void Animation::ModelAnimation::GetMemoryFootprint(int *bytes, int *other)
{
    *bytes = 0;
    *other = 0;
    *bytes += GetListByteSize() + sizeof(ModelAnimation);
    *bytes += name.size() * sizeof(wchar_t);
    if (eventResource.resource != 0)
    {
        *bytes += eventResource.Size();
    }
    *bytes += animationResource.Size();
    *bytes = tracks.count * sizeof(ModelAnimationNode) + *bytes;
}

// FUNCTION: 0x00815950
unsigned int Clip::EventKey::GetTarget()
{
    struct
    {
        unsigned int defaultValue;
        Gff4::TemplateView view;
    } lookup;
    lookup.defaultValue = 0;
    void *field = GetTemplateView(&lookup.view)->GetFieldByIndex(2);
    return ReadDword(static_cast<unsigned int *>(field), &lookup.defaultValue);
}

namespace
{
static __forceinline unsigned SweepEventCount(Gff4::ListReader *reader)
{
    unsigned *p = static_cast<volatile Gff4::ListReader *>(reader)->first;
    return p ? *p : 0;
}

struct EventOutSlot
{
    void *ptr;
};

} // namespace

static __forceinline void *__cdecl operator new(size_t, EventOutSlot slot) throw()
{
    return slot.ptr;
}

namespace
{

struct EventLookup
{
    Gff4::StructReader reader;
    Gff4::TemplateView view;
    __forceinline Gff4::StructReader &GetElement(Gff4::ListReader &list, unsigned index)
    {
        EventOutSlot slot = {&reader};
        return *::new (slot) Gff4::StructReader(list.GetStructElement(index));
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

// FUNCTION: 0x00815990
int Animation::ModelAnimation::SweepEvents(unsigned int owner, const wchar_t *nodeName, double dt, double currentTime,
                                           double previousTime, float blendStart, int initialIndex, bool looping,
                                           bool emit)
{
    int direction = currentTime >= previousTime ? 1 : -1;
    int index = initialIndex + direction;
    int lastIndex = initialIndex;
    double distance = direction > 0 ? currentTime - previousTime : previousTime - currentTime;
    if (dt > 0.0 && eventList.first != 0 && static_cast<float>(SweepEventCount(&eventList)) > 0.0f)
    {
        double elapsed = 0.0;
        double lastTime = previousTime;
        int count = SweepEventCount(&eventList);
        SampledEvent sample;
        sample.key.image = 0;
        sample.key.imageSize = 0;
        sample.key.dataPtr = 0;
        if (looping)
        {
            if (index < 0)
                index = count - 1;
            else if (index >= count)
                index = 0;
        }
        for (;;)
        {
            if (direction > 0)
            {
                if (looping && index >= count)
                {
                    index = 0;
                    elapsed += clipLength - lastTime;
                    lastTime = 0.0;
                }
                if (index >= count)
                    break;
                sample.Read(eventList, index);
                double delta = sample.time - lastTime;
                if (delta < 0.0 || (delta == 0.0 && index == lastIndex))
                    delta += clipLength;
                elapsed += delta;
                lastTime = sample.time;
                if (!(elapsed <= distance))
                    break;
                if (emit)
                    sample.Emit(owner, nodeName);
                lastIndex = index;
                index += direction;
            }
            else
            {
                if (looping && index < 0)
                {
                    index = count - 1;
                    elapsed += lastTime;
                    lastTime = clipLength;
                }
                if (index < 0)
                    break;
                sample.Read(eventList, index);
                double delta = lastTime - sample.time;
                if (delta < 0.0 || (delta == 0.0 && index == lastIndex))
                    delta += clipLength;
                elapsed += delta;
                lastTime = sample.time;
                if (!(elapsed <= distance))
                    break;
                if (emit)
                    sample.Emit(owner, nodeName);
                lastIndex = index;
                index += direction;
            }
        }
    }
    if (!looping)
    {
        if (blendStart >= 0.0f)
        {
            if (direction > 0)
            {
                if (blendStart > previousTime && blendStart <= currentTime)
                {
                    AnimEvent *event = new AnimEvent(owner, nodeName, blendStart, L"", 11);
                    AnimationManager::Get()->AddEvent(event, 1);
                }
            }
            else
            {
                float threshold = clipLength - blendStart;
                if (threshold < previousTime && threshold >= currentTime)
                {
                    AnimEvent *event = new AnimEvent(owner, nodeName, blendStart, L"", 11);
                    AnimationManager::Get()->AddEvent(event, 1);
                }
            }
        }
        if (direction > 0)
        {
            if (clipLength > previousTime && clipLength <= currentTime)
            {
                AnimEvent *event = new AnimEvent(owner, nodeName, clipLength, L"", 13);
                AnimationManager::Get()->AddEvent(event, 1);
            }
        }
        else if (previousTime > 0.0 && currentTime <= 0.0)
        {
            AnimEvent *event = new AnimEvent(owner, nodeName, clipLength, L"", 13);
            AnimationManager::Get()->AddEvent(event, 1);
        }
    }
    return lastIndex;
}

// FUNCTION: 0x00815EE0
int Animation::ModelAnimation::FindEventIndex(double t)
{
    unsigned i = 0;
    Gff4::ListReader *lr = &eventList;
    bool found = false;
    unsigned count = 0;
    int result = -1;
    if (lr->first != 0)
    {
        count = GetListCount(lr);
    }
    for (; !found && t > 0.0 && i < count; ++i)
    {
        Gff4::StructReader rd;
        rd = (const Gff4::StructReader &)lr->GetStructElement(i);
        double dv = ReadDoubleAt(&rd, 0, 0.0);
        if (t > dv)
        {
            result = (int)i;
        }
        else
        {
            found = true;
        }
    }
    return result;
}

static __forceinline char *ImageDataAt(Gff4::ImageHeader *image, unsigned int raw)
{
    return reinterpret_cast<char *>(image) + image->dataBase + raw;
}

static __forceinline unsigned int ImageAddr(Gff4::ImageHeader *image)
{
    return reinterpret_cast<unsigned int>(image);
}

// Points list at the list a struct field names, or empties it.
static __forceinline void ResolveList(Gff4::ListReader &list, const Gff4::StructReader &reader,
                                      const Gff4::Field *field)
{
    unsigned int raw;
    if (field && (memcpy(&raw, reader.dataPtr + field->offset, sizeof(raw)), raw != ~0u))
    {
        unsigned int type = static_cast<unsigned short>(field->typeWord);
        Gff4::ImageHeader *image = reader.image;
        list.base = ImageDataAt(image, raw);
        list.imageAddress = ImageAddr(image);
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
    if (field && (memcpy(&raw, reader.dataPtr + field->offset, sizeof(raw)), raw != ~0u))
    {
        Gff4::ImageHeader *image = reader.image;
        list.elementType = static_cast<unsigned short>(field->typeWord);
        list.base = ImageDataAt(image, raw);
        list.imageAddress = ImageAddr(image);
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

// FUNCTION: 0x00815FB0
void Animation::ModelAnimation::Load()
{
    if (isLoaded)
        return;
    if (animationResource.resource)
    {
        Gff4::StructReader reader(0, 0, 0);
        Gff4::ImageView image(animationResource.Data(), animationResource.Size());
        if (image.IsValid())
        {
            Gff4::StructReader root;
            reader = *static_cast<Gff4::StructReader *>(image.GetRootStructReader(&root));
        }
        float duration = ReadFloatField(reader, Gff4::FieldId::AnimationAnimLength, 0);
        clipLength = duration;
        isAdditive = ReadByteField(reader, Gff4::FieldId::AnimationIsAdditive, 0) != 0;
        isOverride = ReadByteField(reader, Gff4::FieldId::AnimationIsOverride, 0) != 0;
        ignoreScale = ReadByteField(reader, Gff4::FieldId::AnimationIgnoreScale, 0) != 0;
        overridePriority = ReadDwordField(reader, Gff4::FieldId::AnimationOverridePriority, 0);
        name.Assign(ReadStringField(reader, Gff4::FieldId::AnimationName, 0));
        Gff4::ListReader list;
        ResolveList(list, reader, reader.GetTemplateView().FindFieldById(Gff4::FieldId::AnimationNodeList));
        unsigned int count = list.first ? *list.first : 0;
        ModelAnimationNode *nodes = new ModelAnimationNode[list.first ? *list.first : 0];
        ModelAnimationNode *node = nodes;
        if (count > 0)
        {
            const wchar_t *defaultName = 0;
            unsigned char defaultTarget = 0;
            for (unsigned int i = 0; i < count; i++, ++node)
            {
                Gff4::StructReader item = list.GetStructElement(i);
                Gff4::Field *field = item.GetTemplateView().FindFieldById(Gff4::FieldId::AnimationNodeName);
                const wchar_t *trackName = static_cast<const wchar_t *>(item.ReadStringPtr(field, &defaultName));
                field = item.GetTemplateView().FindFieldById(Gff4::FieldId::AnimationTarget);
                unsigned char target = item.ReadByte(field, &defaultTarget);
                unsigned int keySize = g_keySizeByTarget[target];
                Gff4::GenericRef ref;
                // The matched MakeTrackRef takes the item reader in ECX.
                reinterpret_cast<ModelAnimation *>(&item)->MakeTrackRef(
                    &ref, item.GetTemplateView().FindFieldById(Gff4::FieldId::AnimationNodeData));
                Gff4::StructReader track;
                ref.GetStructReader(reinterpret_cast<unsigned int *>(&track));
                unsigned int *keys =
                    ResolveList(track, track.GetTemplateView().FindFieldById(Gff4::FieldId::AnimationNodeData)).first;
                unsigned int keyCount = keys ? *keys : 0;
                Animation::KeyTrack &keyTrack = node->keyTrack;
                node->name = trackName;
                node->ownsKeyData = 1;
                node->keyType = target;
                keyTrack.count = keyCount;
                keyTrack.stride = keySize;
                keyTrack.duration = duration;
                keyTrack.data = reinterpret_cast<unsigned char *>(keys + 1);
            }
        }
        tracks.count = count;
        tracks.data = nodes;
    }
    if (eventResource.resource)
    {
        Gff4::ImageView image(eventResource.Data(), eventResource.Size());
        if (image.IsValid())
        {
            Gff4::StructReader reader;
            image.GetRootStructReader(&reader);
            eventList = ResolveList(reader, reader.GetTemplateView().FindFieldById(Gff4::FieldId::AnimationEventList));
        }
    }
    isLoaded = 1;
}

// FUNCTION: 0x008164C0
void Animation::ModelAnimation::BindTracks(const ECBase::ECDynArray<GraphicsStructures::ExportValue> &exportValues,
                                           TrackCursor *cursors)
{
    Load();
    unsigned count = exportValues.size();
    const GraphicsStructures::ExportValue *values = exportValues.GetData();
    unsigned out = 0;
    unsigned node = 0;
    if (tracks.count > 0)
    {
        do
        {
            if (out >= count)
                return;
            const wchar_t *key;
            switch (values[out].valueType)
            {
            case 0:
                key = values[out].GetName<0>();
                break;
            case 1:
                key = values[out].GetName<1>();
                break;
            case 2:
                key = values[out].GetName<2>();
                break;
            case 3:
                key = values[out].GetName<3>();
                break;
            default:
                key = L"";
                break;
            }
            int r = wcscmp(tracks.data[node].name, key);
            if (r == 0)
            {
                cursors[out].keys = tracks.data[node].GetKeys();
                cursors[out].key = 0;
                out++;
                node++;
            }
            else if (r < 0)
            {
                node++;
            }
            else
            {
                cursors[out].keys = 0;
                cursors[out].key = 0;
                out++;
            }
        } while (node < tracks.count);
    }
    for (; out < count; out++)
    {
        cursors[out].keys = 0;
        cursors[out].key = 0;
    }
}

// FUNCTION: 0x00816770
Animation::ModelAnimation::ModelAnimation(Resources *res1, Resources *res2)
    : Multithreading::SynchSafePointerList<ModelAnimation>(), name(), animationResource(*res1), eventResource(*res2),
      eventList(0, 0, 0, 0)
{
    overridePriority = 1;
    isOverride = 0;
    isAdditive = 0;
    tracks.data = 0;
    isLoaded = 0;
    Load();
}

// FUNCTION: 0x00816870
Animation::ModelAnimation::~ModelAnimation()
{
    delete[] tracks.data;
}

template <> bool std::vector<Multithreading::SynchSafePointer<void> *>::empty() const;

// FUNCTION: 0x00816660
template <> Multithreading::SynchSafePointerList<Animation::ModelAnimation>::SynchSafePointerList()
{
    this->strongCount = 0;
}

// FUNCTION: 0x008166B0
template <> Multithreading::SynchSafePointerList<Animation::ModelAnimation>::~SynchSafePointerList()
{
    Multithreading::SynchSafePointerList<Animation::ModelAnimation> *self = this;
    Multithreading::ScopedLock lock(&self->mutex, false);
    lock.Lock(-1);
    ECBase::ECDynArray<Multithreading::SynchSafePointer<void> *> *v = &self->holders;
    while (!v->empty())
    {
        ((Multithreading::SynchSafePointer<Animation::ModelAnimation> *)v->Back())->operator=(0);
        v = &self->holders;
    }
}
