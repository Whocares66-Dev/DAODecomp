// The original translation unit of the object 0x005CF920..0x005D1FA0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/WorldPCH.h"
#include "Math/MathEpsilon.h"
#include "Math/MathPi.h"
#include "IAreaLayout.h"
#include "EC/ChunkManager.h"
#include "Gff4/ImageView.h"
#include "Gff4/StructReader.h"
#include "Gff4/ListReader.h"
#include "Gff4/TemplateView.h"
#include "Graphics/ISceneInstance.h"
#include "Physics/IPhysicsScene.h"
#include "Math/CollisionOutputParameter.h"
#include "GameModeLoadingState.h"
#include "EC/CExteriorChunk.h"
#include "GraphicsStructures/SpeedTreeForest.h"
#include "GraphicsStructures/CSpeedTreeWind.h"
#include "ILayoutPolicy.h"
#include "CResRef.h"
#include "EC/ChunkViewer.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "GraphicsStructures/SpeedTreeLibrary.h"
#include "FixedArray.h"
#include "EclipseGame.h"
#include "AtmosphereSky.h"
#include "Math/Float4.h"
#include "CRoom.h"
#include "ECMemory/Pools.h"
#include "LodManager.h"
#include "Graphics/ICamera.h"
#include <math.h>
#include "Renderer/FrameBufferEffect.h"
#include "Renderer/FrameBufferFilter.h"
#include "Renderer/FBIDumpRenderTarget.h"
#include "Renderer/FBEffectBuilderXML2.h"
#include "Renderer/FBFloat32Resource.h"
#include "Renderer/FBIRunSemantic.h"
#include "Renderer/FrameBufferStage.h"
#include "Renderer/SubmissionQueueProgram.h"
#include <wchar.h>
#include "Renderer/FrameBufferResource.h"
#include "ECBase/ECDynArrayOps.h"
#include <stdlib.h>
#include <string.h>
#include <xmmintrin.h>
#include "Quaternion.h"
#include "Resources.h"
#include "ResourceHandle.h"
#include "ECBase/ECDynArray.h"
#include "Map.h"

template <> Map<int, int>::Tree::iterator Map<int, int>::Tree::find(const int &);

// The rooms' element, or the static default past the end, as the layout's
// members read it inline (the address library's
// FixedArray<IRoomLayout*>::s_default 0x00C326EC)
inline IRoomLayout **RoomSlot(FixedArray<IRoomLayout *> &rooms, unsigned int i)
{
    if (i >= rooms.count)
        return &FixedArray<IRoomLayout *>::s_default;
    return static_cast<IRoomLayout **>(rooms.data) + i;
}

extern ECBase::ECString g_emptyString;

extern int g_chunkTeleportLoading;

namespace SpeedTree
{
void __cdecl SetAllocator();

}

namespace EC
{
void GetRoomResourceSizes(int mode, ECBase::ECString *name, bool layoutChunk, int *size, int *gpuSize);

}

static inline IRoomLayout *&RoomRef(FixedArray<IRoomLayout *> &rooms, unsigned int i)
{
    if (i >= rooms.count)
        return FixedArray<IRoomLayout *>::s_default;
    return static_cast<IRoomLayout **>(rooms.data)[i];
}

static inline Graphics::IBaseObject *CreateSkydome(const ECBase::ECString &modelName,
                                                          const ECBase::ECString &objectName)
{
    GraphicsStructures::GraphicsStructuresManager *manager = GraphicsStructures::GraphicsStructuresManager::Get();
    return manager->CreateObjectFromArgs(
        const_cast<ECBase::ECString *>(&modelName), const_cast<ECBase::ECString *>(&objectName), -1, -1, 0,
        &g_emptyString, &g_emptyString);
}

extern int g_graphicsDetailLevel;

extern void *g_pendingFBBind;

typedef WStringMap<Renderer::FrameBufferResource *>::Map ResourceMap;

typedef ResourceMap::_Mybase ResourceTree;

// From src/Conversation/0x00A3C030_CutsceneShake_FillRandom.cpp
// Candidate for 0x00A3C030 CutsceneShake_FillRandom.

int __cdecl rand();

static inline void Accumulate(float *dest, double value)
{
    value += *dest;
    *dest = static_cast<float>(value);
}

#include "EC/RoomBounds.h"
#include <new>
#include "EC/RoomBoundsMap.h"
class AtmosphereConstants;
struct Vector3;

// FUNCTION: 0x005CF920
ECBase::ECString *EC::ChunkManager::GetTreeController(int index)
{
    if (index <= i84 && arr80 != 0)
    {
        return arr80 + index;
    }
    return &g_emptyString;
}

// FUNCTION: 0x005CF950
void __thiscall EC::ChunkManager::SetChunkSize(float width, float height)
{
    static float s_minChunkExtent = 32.0f;
    fa8 = width;
    fac = height;
    float r = (height < width) ? width : height;
    width = r;
    float m = (width > s_minChunkExtent) ? width : s_minChunkExtent;
    width = m;
    fb0 = width * 1.409999966621399;
}

static inline void CopyCollisionPoint3(Math::CollisionOutputParameter::Point3 &dst,
                                       const Math::CollisionOutputParameter::Point3 &src)
{
    dst.x = src.x;
    dst.y = src.y;
    dst.z = src.z;
}

// Matches std::_Copy_opt<Math::CollisionOutputParameter *> at 0x005CF9B0 (141B):
// inlining Point3 assignment splits the induction variables at +0x10.
template <>
inline __declspec(noinline) Math::CollisionOutputParameter *__cdecl std::_Copy_opt<
    Math::CollisionOutputParameter *, Math::CollisionOutputParameter *, std::forward_iterator_tag>(
    Math::CollisionOutputParameter *_First, Math::CollisionOutputParameter *_Last,
    Math::CollisionOutputParameter *_Dest, std::forward_iterator_tag, std::_Nonscalar_ptr_iterator_tag,
    std::_Range_checked_iterator_tag)
{
    for (; _First != _Last; ++_Dest, ++_First)
    {
        _Dest->writtenFields = _First->writtenFields;
        CopyCollisionPoint3(_Dest->point, _First->point);
        CopyCollisionPoint3(_Dest->normal, _First->normal);
        _Dest->collisionMask = _First->collisionMask;
        _Dest->ownerSimulatable = _First->ownerSimulatable;
        _Dest->objectId = _First->objectId;
        _Dest->i2C = _First->i2C;
        _Dest->f30 = _First->f30;
        _Dest->roomId = _First->roomId;
        _Dest->soundMaterial = _First->soundMaterial;
        _Dest->physicsActor = _First->physicsActor;
    }
    return _Dest;
}

namespace ECBase
{
template <> inline void ECDynArrayResizeDefault(std::vector<Math::CollisionOutputParameter> &v, unsigned int n)
{
    v.resize(n);
}

} // namespace ECBase

// Folded with FixedArray<unsigned int>::Resize (0x007CB2F0).
template <> inline __declspec(noinline) void FixedArray<IRoomLayout *>::Resize(unsigned int count)
{
    if (count > 0)
    {
        IRoomLayout **dst = new IRoomLayout *[count]();
        unsigned int n = this->count;
        if (count < this->count)
            n = count;
        unsigned int i = 0;
        if (n > 0)
        {
            do
            {
                dst[i] = Data()[i];
                ++i;
            } while (i < n);
        }
        ::operator delete(data);
        data = dst;
        this->count = count;
    }
    else
    {
        Free();
    }
}

// Slot 5: the exe shares this body with the other `return 0` functions (0x004137B0).
IRoomLayout *IAreaLayout::GetLayoutChunk()
{
    return 0;
}

// From src/World/0x005CFA40_IAreaLayout_Clear.cpp
// FUNCTION: 0x005CFA40
void IAreaLayout::Clear()
{
    if (this->rooms.count > 0)
    {
        this->rooms.DeleteAll();
    }
    if (this->arr80 != 0)
    {
        delete[] this->arr80;
        this->arr80 = 0;
    }
    if (this->p4a0 != 0)
    {
        operator delete(this->p4a0);
        this->p4a0 = 0;
        this->p4a4 = 0;
    }
}

// From src/World/0x005CFAC0_IAreaLayout_GetRoomAtIndex.cpp
// FUNCTION: 0x005CFAC0
IRoomLayout *IAreaLayout::GetRoomAtIndex(int index)
{
    IRoomLayout *result = 0;
    if (index < (int)rooms.count)
        result = *RoomSlot(rooms, index);
    return result;
}

// From src/World/0x005CFAF0_IAreaLayout_GetRoomById.cpp
// FUNCTION: 0x005CFAF0
IRoomLayout *IAreaLayout::GetRoomById(int id)
{
    unsigned int count = rooms.count;
    unsigned int i = 0;
    if (count > 0)
    {
        do
        {
            if (*RoomSlot(rooms, i) != 0)
            {
                if ((*RoomSlot(rooms, i))->roomId == id)
                    goto found;
            }
            i = i + 1;
        } while (i < count);
    }
    return 0;
found:
    return *RoomSlot(rooms, i);
}

// FUNCTION: 0x005CFB70
void EC::ChunkManager::SetAtmosphere(AtmosphereConstants *src)
{
    liveAtmosphere.AtmosphereConstants::operator=(*src);
    liveAtmosphere.dirty = 1;
    reinterpret_cast<AtmosphereSky &>(liveAtmosphere).Recompute(this, 0.0f, 1.0003f, 2.545e25f, 0.0035f);
}

// From src/World/0x005CFBD0_EC_ChunkManager_ResetAtmosphere.cpp
// FUNCTION: 0x005CFBD0
void EC::ChunkManager::ResetAtmosphere()
{
    SetAtmosphere(&this->areaAtmosphere);
}

// RoomAt uses the same inlined lookup and default at 0x00BF9CB0.
// FUNCTION: 0x005CFC70
template <> Math::CollisionOutputParameter *ECBase::ECDynArray<Math::CollisionOutputParameter>::At(unsigned int index)
{
    if (index < InlineSize())
        return &CheckedAt(index);
    return &s_default;
}

// From src/World/0x005CFCB0_EC_RoomBounds_RoomBounds.cpp
// FUNCTION: 0x005CFCB0
EC::RoomBounds::RoomBounds(const float *min, const float *max, const wchar_t *n)
    : minX(min[0]), minY(min[1]), minZ(min[2]), maxX(max[0]), maxY(max[1]), maxZ(max[2]), name(n)
{
}

// FUNCTION: 0x005CFCF0 std::vector<Math::CollisionOutputParameter>::size
template std::vector<Math::CollisionOutputParameter>::size_type std::vector<Math::CollisionOutputParameter>::size()
    const;

// FUNCTION: 0x005CFD60
void EC::ChunkManager::ReadGlobalWindName(Gff4::StructReader *gff)
{
    s2c = gff->ReadWStringById(0xbd3, ECBase::ECString());
}

// FUNCTION: 0x005CFED0
void EC::ChunkManager::ReadTreeControllers(Gff4::StructReader *reader)
{
    struct __declspec(align(16)) Workspace
    {
        Math::Vector4f out;
        union Storage {
            Gff4::TemplateView view;
            struct
            {
                float x, y, z, w;
            } defaults;
        } storage;
        Gff4::ListReader list;
        Gff4::TemplateView view;
    } work;

    reader->ReadList(&work.list, reader->GetTemplateView(&work.storage.view)->FindFieldById(0xd1b));
    unsigned int *listData = work.list.first;
    if (listData != 0)
    {
        unsigned int count = *listData;
        if (count != 0)
        {
            i84 = count;
            ECBase::ECString *controllers = new ECBase::ECString[count];
            arr80 = controllers;
            int i = 0;
            if (i < i84)
            {
                const wchar_t *empty = 0;
                int offset = 0;
                do
                {
                    typedef Gff4::StructReader *(Gff4::ListReader::*ReadElement)(Gff4::StructReader *, unsigned int);
                    ReadElement read = reinterpret_cast<ReadElement>(&Gff4::ListReader::GetStructElement);
                    // The element reader reuses the view's slot (a StructReader has constructors, so it cannot join the union).
                    Gff4::StructReader *element = reinterpret_cast<Gff4::StructReader *>(&work.storage);
                    (work.list.*read)(element, i);
                    Gff4::Field *field = element->GetTemplateView((Gff4::TemplateView *)&work.out)->FindFieldById(0xd19);
                    const wchar_t *name = element->ReadStringPtr(field, &empty);
                    arr80[offset].Assign(name);
                    ++offset;
                    ++i;
                } while (i < i84);
            }
        }
    }
    if (reader->GetTemplateView(&work.storage.view)->FindFieldById(0xd31) != 0)
    {
        work.storage.defaults.x = 0.0f;
        work.storage.defaults.y = 0.0f;
        work.storage.defaults.z = 0.0f;
        work.storage.defaults.w = 1.0f;
        reader->ReadFloatVector4(&work.out, reader->GetTemplateView(&work.view)->FindFieldById(0xd31),
                                 &work.storage.defaults.x);
        v90 = work.out;
    }
}

// Reuse aligned storage across the vector and view phases.
struct __declspec(align(16)) AtmosphereReadWorkspace
{
    typedef struct
    {
        float x, y, z, w;
    } Quad;
    union {
        Quad f;
        Gff4::TemplateView view;
    } a, b;
    Gff4::TemplateView view;
    // The vector slots share storage with the views; a union cannot hold Math::Vector4f (user constructors).
    static Math::Vector4f *Vec(Quad *slot)
    {
        return (Math::Vector4f *)slot;
    }
};

// FUNCTION: 0x005D00B0
void EC::ChunkManager::ReadAtmosphere(Gff4::StructReader *gff)
{
    // The live constants start with the sky fields used by SetDefaults.
    reinterpret_cast<AtmosphereSky &>(liveAtmosphere).SetDefaults(0);
    AtmosphereReadWorkspace work;
    bool needsFallbackColor = true;
    Gff4::Field *field;
    field = gff->GetTemplateView(&work.b.view)->FindFieldById(0x57e4);
    float zero;
    if (field)
    {
        Gff4::StructReader reader = gff->GetStructField(field);
        zero = 0.0f;
        liveAtmosphere.m34 =
            (field = reader.GetTemplateView(&work.b.view)->FindFieldById(0x57f8), reader.ReadFloat(field, &zero));
        zero = 0.0f;
        liveAtmosphere.m38 =
            (field = reader.GetTemplateView(&work.b.view)->FindFieldById(0x57f9), reader.ReadFloat(field, &zero));
        zero = 0.0f;
        liveAtmosphere.m3c =
            (field = reader.GetTemplateView(&work.b.view)->FindFieldById(0x57fa), reader.ReadFloat(field, &zero));
        zero = 0.0f;
        liveAtmosphere.m40 =
            (field = reader.GetTemplateView(&work.b.view)->FindFieldById(0x57fb), reader.ReadFloat(field, &zero));
        zero = 0.0f;
        liveAtmosphere.m44 =
            (field = reader.GetTemplateView(&work.b.view)->FindFieldById(0x57fc), reader.ReadFloat(field, &zero));
        zero = 0.0f;
        liveAtmosphere.m48 =
            (field = reader.GetTemplateView(&work.b.view)->FindFieldById(0x57fe), reader.ReadFloat(field, &zero));
        Math::Vector4f &a = *work.Vec(&work.a.f);
        Math::Vector4f &b = *work.Vec(&work.b.f);
        if (reader.GetTemplateView(&work.b.view)->FindFieldById(0x57f7))
        {
            a.x = 0;
            a.y = 0;
            a.z = 0;
            reader.ReadFloatVector3(&b, reader.GetTemplateView(&work.view)->FindFieldById(0x57f7), &a.x);
            liveAtmosphere.m28 = b.x;
            liveAtmosphere.m2c = b.y;
            liveAtmosphere.m30 = b.z;
            needsFallbackColor = false;
        }
        if (reader.GetTemplateView(&work.view)->FindFieldById(0x5800))
        {
            zero = 0;
            liveAtmosphere.m4c =
                (field = reader.GetTemplateView(&work.view)->FindFieldById(0x5800), reader.ReadFloat(field, &zero));
        }
        else
            liveAtmosphere.m4c = 1.0f;
        if (reader.GetTemplateView(&work.view)->FindFieldById(0x5801))
        {
            Math::Vector4f &a = *work.Vec(&work.b.f);
            Math::Vector4f &b = *work.Vec(&work.a.f);
            a.x = 0;
            a.y = 0;
            a.z = 0;
            reader.ReadFloatVector3(&b, reader.GetTemplateView(&work.view)->FindFieldById(0x5801), &a.x);
            liveAtmosphere.m00 = b.x;
            liveAtmosphere.m04 = b.y;
            liveAtmosphere.m08 = b.z;
        }
        if (reader.GetTemplateView(&work.view)->FindFieldById(0x5802))
        {
            zero = 0.0f;
            liveAtmosphere.m0c =
                (field = reader.GetTemplateView(&work.view)->FindFieldById(0x5802), reader.ReadFloat(field, &zero));
        }
        if (reader.GetTemplateView(&work.view)->FindFieldById(0x5803))
        {
            zero = 0.0f;
            liveAtmosphere.m10 =
                (field = reader.GetTemplateView(&work.view)->FindFieldById(0x5803), reader.ReadFloat(field, &zero));
        }
        if (reader.GetTemplateView(&work.view)->FindFieldById(0x5805))
        {
            zero = 0;
            liveAtmosphere.m1c =
                (field = reader.GetTemplateView(&work.view)->FindFieldById(0x5805), reader.ReadFloat(field, &zero));
        }
        else
            liveAtmosphere.m1c = liveAtmosphere.m0c;
        if (reader.GetTemplateView(&work.view)->FindFieldById(0x5806))
        {
            zero = 0;
            liveAtmosphere.m20 =
                (field = reader.GetTemplateView(&work.view)->FindFieldById(0x5806), reader.ReadFloat(field, &zero));
        }
        else
            liveAtmosphere.m20 = liveAtmosphere.m10;
        if (reader.GetTemplateView(&work.view)->FindFieldById(0x5807))
        {
            zero = 0.0f;
            liveAtmosphere.m24 =
                (field = reader.GetTemplateView(&work.view)->FindFieldById(0x5807), reader.ReadFloat(field, &zero));
        }
        if (reader.GetTemplateView(&work.view)->FindFieldById(0x5804))
        {
            zero = 0.0f;
            liveAtmosphere.m14 =
                (field = reader.GetTemplateView(&work.view)->FindFieldById(0x5804), reader.ReadFloat(field, &zero));
        }
        if (reader.GetTemplateView(&work.view)->FindFieldById(0x58ac))
        {
            zero = 0.0f;
            liveAtmosphere.m74 =
                (field = reader.GetTemplateView(&work.view)->FindFieldById(0x58ac), reader.ReadFloat(field, &zero));
        }
        if (reader.GetTemplateView(&work.view)->FindFieldById(0x58ad))
        {
            zero = 0.0f;
            liveAtmosphere.m78 =
                (field = reader.GetTemplateView(&work.view)->FindFieldById(0x58ad), reader.ReadFloat(field, &zero));
        }
        if (reader.GetTemplateView(&work.view)->FindFieldById(0x58ae))
        {
            zero = 0.0f;
            liveAtmosphere.m80 =
                (field = reader.GetTemplateView(&work.view)->FindFieldById(0x58ae), reader.ReadFloat(field, &zero));
        }
        if (reader.GetTemplateView(&work.view)->FindFieldById(0x58af))
        {
            zero = 0.0f;
            liveAtmosphere.m7c =
                (field = reader.GetTemplateView(&work.view)->FindFieldById(0x58af), reader.ReadFloat(field, &zero));
        }
    }
    if (needsFallbackColor)
    {
        Math::Vector4f &color = *work.Vec(&work.b.f);
        Math::Vector4f defaultColor;
        defaultColor.x = 0;
        defaultColor.y = 0;
        defaultColor.z = 0;
        defaultColor.w = 0;
        gff->ReadVector4ById(&color, 0xc50, &defaultColor);
        zero = (float)fabs(color.x) * 0.29899999499320984 + (float)fabs(color.y) * 0.5870000123977661 +
               (float)fabs(color.z) * 0.11400000005960464;
        if (zero > 0.10000000149011612)
        {
            liveAtmosphere.m28 = color.x;
            liveAtmosphere.m2c = color.y;
            liveAtmosphere.m30 = color.z;
        }
        else
        {
            liveAtmosphere.m28 = 1.0f;
            liveAtmosphere.m2c = 1.0f;
            liveAtmosphere.m30 = 1.0f;
        }
    }
    field = gff->GetTemplateView(&work.view)->FindFieldById(0x5848);
    if (field)
    {
        Math::Vector4f &a = *work.Vec(&work.b.f);
        Math::Vector4f &b = *work.Vec(&work.a.f);
        Gff4::StructReader reader = gff->GetStructField(field);
        zero = 0.0f;
        liveAtmosphere.m54 =
            (field = reader.GetTemplateView(&work.view)->FindFieldById(0x585c), reader.ReadFloat(field, &zero));
        zero = 0.0f;
        liveAtmosphere.m58 =
            (field = reader.GetTemplateView(&work.view)->FindFieldById(0x585d), reader.ReadFloat(field, &zero));
        zero = 0.0f;
        liveAtmosphere.m5c =
            (field = reader.GetTemplateView(&work.view)->FindFieldById(0x585e), reader.ReadFloat(field, &zero));
        zero = 0.0f;
        liveAtmosphere.m60 =
            (field = reader.GetTemplateView(&work.view)->FindFieldById(0x585f), reader.ReadFloat(field, &zero));
        zero = 0.0f;
        liveAtmosphere.m64 =
            (field = reader.GetTemplateView(&work.view)->FindFieldById(0x5860), reader.ReadFloat(field, &zero));
        a.x = 0;
        a.y = 0;
        a.z = 0;
        reader.ReadFloatVector3(&b, reader.GetTemplateView(&work.view)->FindFieldById(0x5861), &a.x);
        liveAtmosphere.m68 = b.x;
        liveAtmosphere.m6c = b.y;
        liveAtmosphere.m70 = b.z;
    }
    liveAtmosphere.dirty = 1;
    areaAtmosphere.operator=(liveAtmosphere);
}

// FUNCTION: 0x005D0950
void EC::ChunkManager::ReadLightSubsets(Gff4::StructReader *reader)
{
    typedef FixedArray<unsigned int> Subset;
    Gff4::ListReader list;
    {
        Gff4::TemplateView view;
        reader->ReadList(&list, reader->GetTemplateView(&view)->FindFieldById(0xed8));
    }
    if (!list.first)
        return;
    const unsigned int subsetCount = *list.first;
    if (!subsetCount)
        return;

    unsigned int indexCount;
    {
        unsigned int fallback = 0;
        Gff4::TemplateView view;
        Gff4::Field *field = reader->GetTemplateView(&view)->FindFieldById(0xeda);
        indexCount = reader->ReadDword(field, &fallback);
    }
    // The subset table and all its light indices share one allocation.
    const unsigned int bytes = subsetCount * sizeof(Subset) + indexCount * sizeof(unsigned int);
    // VC8 reuses the incoming pointer slot for the allocation after the last root read.
    reader = static_cast<Gff4::StructReader *>(::operator new(bytes));
    Subset *subsets = reinterpret_cast<Subset *>(reader);
    unsigned int *nextIndex = reinterpret_cast<unsigned int *>(subsets + subsetCount);
    for (unsigned int i = 0; i < subsetCount; ++i)
    {
        Gff4::StructReader element = list.GetStructElement(i);
        Gff4::TemplateView view;
        Gff4::StructReader::ListPointer listRef;
        element.MakeListReader(&listRef, element.GetTemplateView(&view)->FindFieldById(0xed9));
        const char *base = listRef.data;
        const unsigned int offset = listRef.offset;
        const unsigned int count =
            base && offset != 0xffffffffu ? *reinterpret_cast<const unsigned int *>(offset + base) : 0;
        Subset &subset = subsets[i];
        subset.count = count;
        if (count == 0)
        {
            subset.data = 0;
            continue;
        }
        subset.data = nextIndex;
        // The values follow the list's own count word.
        for (unsigned int j = 0; j < count; ++j)
        {
            *nextIndex++ = Gff4::ReadDwordAt(listRef.data, offset + sizeof(unsigned int) + j * sizeof(unsigned int));
        }
    }
    p4a0 = reader;
    p4a4 = subsetCount;
}

extern const unsigned int DAT_00AF046C;

// The out-of-line lookup GetRoomIdOfCell (0x005D0E20) calls (folded in the exe with the other
// Map<int, pointer>::FindValue instances).
// FUNCTION: 0x005D0AB0 Map<int,int>::FindValue

// FUNCTION: 0x005D0B10
EC::RoomBounds &EC::RoomBoundsMap::MapFindValue(const int &key)
{
    std::map<int, RoomBounds>::iterator found;
    found = find(key);
    return found != end() ? found->second : defaultValue;
}

// FUNCTION: 0x005D0C80
void *EC::ChunkManager::GetRoomBoundsMin(void *outVec3, int roomId)
{
    RoomBounds rb = roomBounds.MapFindValue(roomId);
    static_cast<Vector3 *>(outVec3)->CopyXYZ(&rb.minX);
    return outVec3;
}

// FUNCTION: 0x005D0D40
void *EC::ChunkManager::GetRoomBoundsMax(void *outVec3, int roomId)
{
    RoomBounds rb = roomBounds.MapFindValue(roomId);
    static_cast<Vector3 *>(outVec3)->CopyXYZ(&rb.maxX);
    return outVec3;
}

// FUNCTION: 0x005D0E00
ECBase::ECString &EC::ChunkManager::GetRoomName(int roomId)
{
    return roomBounds.MapFindValue(roomId).name;
}

// From src/World/0x005D0E20_EC_ChunkManager_GetRoomIdOfCell.cpp
// FUNCTION: 0x005D0E20
int EC::ChunkManager::GetRoomIdOfCell(int key)
{
    return roomIdOfCell.FindValue(key);
}

// FUNCTION: 0x005D1100
bool EC::RoomBoundsMap::insert(const int &key, const RoomBounds &value)
{
    return std::map<int, RoomBounds>::insert(std::pair<const int, RoomBounds>(key, value)).second;
}

// The scalar fields read through the template: each read has its own zeroed default.
static __forceinline unsigned char ReadByteField(Gff4::StructReader &reader, unsigned int id)
{
    unsigned char value = 0;
    Gff4::Field *field = reader.GetTemplateView().FindFieldById(id);
    return reader.ReadByte(field, &value);
}

static inline unsigned int ReadDwordField(Gff4::StructReader &reader, unsigned int id)
{
    unsigned int value = 0;
    Gff4::Field *field = reader.GetTemplateView().FindFieldById(id);
    return reader.ReadDword(field, &value);
}

static inline float ReadFloatField(Gff4::StructReader &reader, unsigned int id)
{
    float value = 0.0f;
    Gff4::Field *field = reader.GetTemplateView().FindFieldById(id);
    return reader.ReadFloat(field, &value);
}

static inline float ReadFloatId(Gff4::StructReader &reader, unsigned int id)
{
    float value = 0.0f;
    return reader.ReadFloatById(id, &value);
}

// NONMATCHING: 4 bytes differ; declaration-count tie listed in dev/decl-count-flaky.txt (two independent stack loads ebx/eax at +0x672/+0x676 swap)
// FUNCTION: 0x005D1290
bool IAreaLayout::Load(ECBase::ECString *name, int arg2)
{
    const ECBase::ECString &layout = *name;
    layoutName = layout;
    i70 = arg2;
    res420 = Resources::Find(layout + L".arl", DAT_00AF046C);
    if (!res420.resource)
        return false;

    Gff4::ImageView image(res420.Data(), res420.Size());
    if (!image.IsValid())
        return false;

    Gff4::StructReader reader;
    image.GetRootStructReader(&reader);
    EC::ChunkManager *chunks = static_cast<EC::ChunkManager *>(this);
    chunks->ReadTreeControllers(&reader);
    chunks->ReadGlobalWindName(&reader);
    chunks->ReadAtmosphere(&reader);
    chunks->ReadLightSubsets(&reader);

    s10 = reader.ReadWStringById(0xbd1, ECBase::ECString());
    {
        float out[4];
        sunlightColor = *static_cast<Math::PointUA4f *>(
            reader.ReadVector4ById(out, 0xc50, &Math::PointUA4f(0.0f, 0.0f, 0.0f, 0.0f)));
    }
    {
        Math::Vector4f direction;
        reader.ReadFloatVector3(&direction, reader.GetTemplateView().FindFieldById(0xc4e),
                                Math::Vector4f(0.0f, 0.0f, 0.0f));
        sunlightDirection.v = direction.v;
    }
    if (reader.GetTemplateView().FindFieldById(0xc4d))
    {
        float out[4];
        sunlightCharacterColor = *static_cast<Math::PointUA4f *>(
            reader.ReadVector4ById(out, 0xc4d, &Math::PointUA4f(0.0f, 0.0f, 0.0f, 0.0f)));
    }
    else
        sunlightCharacterColor = sunlightColor;

    bf0 = ReadByteField(reader, 0xc4c) != 0;
    i78 = ReadDwordField(reader, 0xc39);
    bool exterior = ReadByteField(reader, 0xc32) != 0;
    b74 = !exterior;
    if (reader.GetTemplateView().FindFieldById(0xc3e))
        b74 = ReadByteField(reader, 0xc3e) != 0;

    if (exterior)
    {
        layoutType = 1;
        ia0 = ReadDwordField(reader, 0xc33);
        ia4 = ReadDwordField(reader, 0xc34);
        float width = ReadFloatField(reader, 0xc35);
        float height = ReadFloatField(reader, 0xc36);
        chunks->SetChunkSize(width, height);
        if (!ia0 || !ia4 || fa8 == 0.0f || fac == 0.0f)
            return false;

        Gff4::ListReader list;
        reader.ReadListById(&list, 0xbc8);
        int cells = ia0 * ia4;
        int count = list.first ? *list.first : 0;
        int i = 0;
        if (count > 0)
        {
            unsigned int idDefault = 0;
            void *labelDefault = 0;
            for (; i < count; ++i)
            {
                Gff4::StructReader room = list.GetStructElement(i);
                int id = room.ReadDwordById(0xbd7, &idDefault);
                const wchar_t *label = room.ReadStringById(0xbd9, &labelDefault);
                Math::Vector4f min;
                {
                    Math::Vector4f def(0.0f, 0.0f, 0.0f);
                    room.ReadFloatVector3ById(&min, 0xc44, &def.x);
                }
                Math::Vector4f max;
                {
                    Math::Vector4f def(0.0f, 0.0f, 0.0f);
                    room.ReadFloatVector3ById(&max, 0xc45, &def.x);
                }
                roomIdOfCell.Insert(i, id);
                roomBounds.insert(id, EC::RoomBounds(&min.x, &max.x, label));
            }
        }
        if (count < cells)
        {
            i = count;
            int none = -2;
            for (; i < cells; ++i)
                roomIdOfCell.Insert(i, none);
            roomBounds.insert(-2, EC::RoomBounds());
        }
        if (ReadByteField(reader, 0xc60))
        {
            Math::Vector4f def(0.0f, 0.0f, 0.0f);
            Math::Vector4f tmp;
            v100.v = reader.ReadFloatVector3ById(&tmp, 0xc5d, &def.x)->v;
            v110.z = ReadFloatId(reader, 0xc61);
            v110.x = ReadFloatId(reader, 0xc5e);
            v110.y = ReadFloatId(reader, 0xc5f);
        }
    }
    else
    {
        layoutType = 2;
        Gff4::ListReader list;
        reader.ReadListById(&list, 0xbc8);
        unsigned int count = list.first ? *list.first : 0;
        if (rooms.Size() > 0)
            rooms.DeleteAll();
        rooms.Resize(count);
        if (count > 0)
        {
            unsigned int idDefault = 0;
            void *labelDefault = 0;
            for (unsigned int i = 0; i < count; ++i)
            {
                Gff4::StructReader room = list.GetStructElement(i);
                Gff4::Field *field = room.GetTemplateView().FindFieldById(0xbd7);
                unsigned int id = room.ReadDword(field, &idDefault);
                int key = id;
                field = room.GetTemplateView().FindFieldById(0xbd9);
                const wchar_t *label = room.ReadStringPtr(field, &labelDefault);
                Math::Vector4f min, max;
                room.ReadFloatVector3(&min, room.GetTemplateView().FindFieldById(0xc44),
                                      Math::Vector4f(0.0f, 0.0f, 0.0f));
                room.ReadFloatVector3(&max, room.GetTemplateView().FindFieldById(0xc45),
                                      Math::Vector4f(0.0f, 0.0f, 0.0f));
                roomIdOfCell.entries.insert(std::pair<const int, int>(i, id));
                roomBounds.insert(key, EC::RoomBounds(min, max, label));
            }
        }
    }

    {
        Math::Vector4f value;
        reader.ReadFloatVector3(&value, reader.GetTemplateView().FindFieldById(0xc42),
                                Math::Vector4f(0.0f, 0.0f, 0.0f));
        v50.v = value.v;
    }
    Gff4::TemplateView view;
    {
        Math::Vector4f value;
        reader.ReadFloatVector3(&value, reader.GetTemplateView(&view)->FindFieldById(0xc43),
                                Math::Vector4f(0.0f, 0.0f, 0.0f));
        v60.v = value.v;
    }
    // An address-taken local in a last scope: VC8 packs the frame like the exe only with it (0x158, not 0x178).
    {
        int unused = 0;
        int *p = &unused;
        (void)p;
    }
    return true;
}

// Match std::_Fill (0x00538890, 124B) and std::_Copy_backward_opt (0x005381B0, 140B) for
// Math::CollisionOutputParameter via CopyCollisionPoint3 (same induction-variable split as _Copy_opt).
template <>
inline void __cdecl std::_Fill<Math::CollisionOutputParameter *, Math::CollisionOutputParameter>(
    Math::CollisionOutputParameter *_First, Math::CollisionOutputParameter *_Last,
    const Math::CollisionOutputParameter &_Val)
{
    for (; _First != _Last; ++_First)
    {
        _First->writtenFields = _Val.writtenFields;
        CopyCollisionPoint3(_First->point, _Val.point);
        CopyCollisionPoint3(_First->normal, _Val.normal);
        _First->collisionMask = _Val.collisionMask;
        _First->ownerSimulatable = _Val.ownerSimulatable;
        _First->objectId = _Val.objectId;
        _First->i2C = _Val.i2C;
        _First->f30 = _Val.f30;
        _First->roomId = _Val.roomId;
        _First->soundMaterial = _Val.soundMaterial;
        _First->physicsActor = _Val.physicsActor;
    }
}

template <>
inline Math::CollisionOutputParameter *__cdecl std::_Copy_backward_opt<
    Math::CollisionOutputParameter *, Math::CollisionOutputParameter *, std::forward_iterator_tag>(
    Math::CollisionOutputParameter *_First, Math::CollisionOutputParameter *_Last,
    Math::CollisionOutputParameter *_Dest, std::forward_iterator_tag, std::_Nonscalar_ptr_iterator_tag,
    std::_Range_checked_iterator_tag)
{
    while (_First != _Last)
    {
        --_Last;
        --_Dest;
        _Dest->writtenFields = _Last->writtenFields;
        CopyCollisionPoint3(_Dest->point, _Last->point);
        CopyCollisionPoint3(_Dest->normal, _Last->normal);
        _Dest->collisionMask = _Last->collisionMask;
        _Dest->ownerSimulatable = _Last->ownerSimulatable;
        _Dest->objectId = _Last->objectId;
        _Dest->i2C = _Last->i2C;
        _Dest->f30 = _Last->f30;
        _Dest->roomId = _Last->roomId;
        _Dest->soundMaterial = _Last->soundMaterial;
        _Dest->physicsActor = _Last->physicsActor;
    }
    return _Dest;
}

// The out-of-range hit of a raycast's result array (0x00BF9CB0; read inline,
// like ECDynArray's default)
inline Math::CollisionOutputParameter &HitAt(ECBase::ECDynArray<Math::CollisionOutputParameter> &hits,
                                                    unsigned int i)
{
    if (i < hits.InlineSize())
        return hits.CheckedAt(i);
    return ECBase::ECDynArray<Math::CollisionOutputParameter>::s_default;
}

// From src/World/0x005D1E00_IAreaLayout_RoomAt.cpp
// FUNCTION: 0x005D1E00
IRoomLayout *IAreaLayout::RoomAt(Graphics::ISceneInstance *scene, const Math::Vector4f *point)
{
    IRoomLayout *room = 0;
    if (scene != 0)
    {
        Physics::IPhysicsScene *ps = scene->GetPhysicsScene(0);
        if (ps != 0)
        {
            float tz = point->z;
            float ty = point->y;
            Math::Vector4f origin;
            origin.x = point->x;
            origin.y = ty;
            origin.z = tz + 2.0;
            Math::Vector4f dir;
            dir.x = 0.0f;
            dir.y = 0.0f;
            dir.z = -1.0f;
            ECBase::ECDynArray<Math::CollisionOutputParameter> results(0);
            ps->RaycastAllRay(&results, &origin.x, &dir.x, 0x20, 0);
            if (results.InlineSize() != 0)
            {
                for (unsigned i = 0; i < results.InlineSize(); ++i)
                {
                    int id = HitAt(results, i).GetId();
                    if (id != -1)
                    {
                        if (!HitAt(results, i).IsFlag())
                        {
                            room = GetRoomById(id);
                            if (room)
                                return room;
                        }
                    }
                }
            }
        }
    }
    return GetLayoutChunk();
}

// FUNCTION: 0x00AD0170 `dynamic initializer for 'ECBase::ECDynArray<Math::CollisionOutputParameter>::s_default''
// FUNCTION: 0x00AD6340 `dynamic atexit destructor for 'ECBase::ECDynArray<Math::CollisionOutputParameter>::s_default''
