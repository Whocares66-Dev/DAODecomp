// The original translation unit of the object 0x00A38550..0x00A38860 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/AnimationPCH.h"
#define NOMINMAX
#include "AnimBase.h"
#include "Gff4/StructReader.h"
#include "Graphics/ISceneInstance.h"
#include "Math/Vector3f.h"
#include "AnimBaseVFX.h"
#include "Animation/KeyedEntryList.h"
#include "CAppearance.h"
#include "Gff4/Field.h"
#include "Gff4/ImageView.h"
#include "GraphicsStructures/Object.h"
#include "SoundEventInstance.h"
#include "AnimModelLods.h"
#include "Graphics/IBaseObject.h"
#include "Graphics/IAnimatable.h"
#include "Quaternion.h"
#include "SoundEmitter.h"
#include "ECBase/ECString.h"
#include "Graphics/IRenderableNode.h"
#include "Graphics/MaterialObjectInstance.h"
#include "GdaTables.h"
#include "Math/Vector4f.h"
#include "Multithreading/ScopedLock.h"
#include "SoundManager.h"
#include "Math/Float4.h"
#include <windows.h>
#include "ECBase/ECDynArray.h"
#include "AnimBaseWield.h"
#include "AnimBaseHead.h"
#include "AnimBaseParts.h"
#include "CRules.h"
#include "ECResMan/ResMan.h"
#include "LodManager.h"
#include "Map.h"
#include "Resources.h"
#include "FacialAnimation/IFaceAnimatable.h"
#include "FacialAnimation/FacialAnimationPlayer.h"
#include "FacialAnimation/FacialAnimationManager.h"
#include "Physics/PhysicsObject.h"
#include "dao_vc8_intrin.h"
#include "Animation/AnimationManager.h"
#include "Animation/AnimationTree.h"
#include "Graphics/MaterialStateOverride.h"
#include "AnimTbi.h"
#include "TintBlock.h"
#include "AnimBase/TreeClipCache.h"
#include <new>

extern ECBase::ECString g_emptyString;

extern CRules *g_rules;

extern const unsigned int DAT_00AF046C;

static __forceinline int ReadEventListOffset(unsigned int offset, char *data)
{
    void *base = reinterpret_cast<void *>(offset);
    int __based(base) *value = (int __based(base) *)(unsigned int)data;
    return *value;
}

static __forceinline Gff4::ListReader ReadEventList(Gff4::StructReader &reader, Gff4::Field *field)
{
    Gff4::ListReader result;
    int offset;
    if (field && (offset = ReadEventListOffset(field->offset, reader.dataPtr)) != -1)
    {
        result.elementType = static_cast<unsigned short>(field->typeWord);
        result.imageAddress = reinterpret_cast<int>(reader.image);
        result.base = reinterpret_cast<char *>(reader.image) + reader.image->dataBase + offset;
        result.imageSize = reader.imageSize;
    }
    else
    {
        result.base = 0;
        result.imageAddress = 0;
        result.imageSize = 0;
        result.elementType = static_cast<unsigned int>(-1);
    }
    return result;
}

// From src/Animation/0x00A38550_AnimBase_ClipEventsEntry_ClipEventsEntry.cpp
// FUNCTION: 0x00A38550
AnimBase::ClipEventsEntry::~ClipEventsEntry()
{
}

// From src/Animation/0x00A385B0_AnimBase_ClipEventsEntry_ClipEventsEntry.cpp
// FUNCTION: 0x00A385B0
AnimBase::ClipEventsEntry::ClipEventsEntry(const ECBase::ECString &clipName, unsigned id)
    : listData(0), listImage(0), listImageSize(0), listType(0), animId(id), valid(0)
{
    resource = Resources::Find(clipName + L".evt", DAT_00AF046C);
    if (resource.resource)
    {
        unsigned size = resource.Size();
        Gff4::ImageView view;
        view.data = resource.Data();
        view.size = size;
        if (view.IsValid())
        {
            Gff4::StructReader sr;
            view.GetRootStructReader(&sr);
            Gff4::Field *fld = sr.GetTemplateView().FindFieldById(0xfb4);
            *reinterpret_cast<Gff4::ListReader *>(&listData) = ReadEventList(sr, fld);
            if (listData)
            {
                valid = 1;
                unsigned idx = const_cast<ECBase::ECString &>(clipName).rfind(L".");
                unsigned count = clipName.size() - idx - 1;
                name = const_cast<ECBase::ECString &>(clipName).Right(count);
            }
        }
    }
}

// From src/Animation/0x00A38780_AnimBase_ClipEventsEntry_GetEventTimeMs.cpp
// FUNCTION: 0x00A38780
int AnimBase::ClipEventsEntry::GetEventTimeMs(int eventId)
{
    union {
        double d;
        unsigned int u[2];
    } local_38;
    Gff4::StructReader local_30;

    local_30.image = 0;
    local_30.imageSize = 0;
    local_30.dataPtr = 0;
    if (valid != 0)
    {
        unsigned int i = 0;
        Gff4::ListReader *list = (Gff4::ListReader *)this;
        unsigned int count = list->GetCount();
        if (count > 0)
        {
            local_38.u[0] = 0;
            do
            {
                local_30 = list->GetStructElement(i);
                void *field = local_30.GetTemplateView().GetFieldByIndex(1);
                int id = local_30.ReadDword(field, &local_38.u[0]);
                if (id == eventId)
                {
                    local_38.d = 0.0;
                    field = local_30.GetTemplateView().GetFieldByIndex(0);
                    return (int)(local_30.ReadDouble(field, &local_38.d) * 1000.0);
                }
                i = i + 1;
                count = list->GetCount();
            } while (i < count);
        }
    }
    return -1;
}
