#include "IAreaLayout.h"
#include "EC/ChunkManager.h"
#include "Gff4/ImageView.h"
#include "Gff4/StructReader.h"
#include "Gff4/ListReader.h"
#include "Gff4/TemplateView.h"
#include "Graphics/ISceneInstance.h"
#include "Physics/IPhysicsScene.h"
#include "Math/CollisionOutputParameter.h"

namespace ECBase
{
template <> __forceinline void ECDynArrayResizeDefault(std::vector<Math::CollisionOutputParameter> &v, unsigned int n)
{
    v.resize(n);
}
} // namespace ECBase

// The rooms' element, or the static default past the end, as the layout's
// members read it inline (the address library's
// FixedArray<IRoomLayout*>::s_default 0x00C326EC)
__forceinline IRoomLayout **RoomSlot(FixedArray<IRoomLayout *> &rooms, unsigned int i)
{
    if (i >= rooms.count)
        return &FixedArray<IRoomLayout *>::s_default;
    return rooms.Data() + i;
}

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

// From src/World/0x005C81D0_IAreaLayout_UnloadRooms.cpp
// FUNCTION: 0x005C81D0
void IAreaLayout::UnloadRooms()
{
    int index = 0;
    int count = (int)GetRoomCount();
    if (count > 0)
    {
        do
        {
            IRoomLayout *room = GetRoomAtIndex(index);
            if (room != 0)
                room->Unload(this, 1);
            index = index + 1;
            count = (int)GetRoomCount();
        } while (index < count);
    }
}

// From src/World/0x005C84D0_IAreaLayout_CountPendingRooms.cpp
// FUNCTION: 0x005C84D0
int IAreaLayout::CountPendingRooms()
{
    int count = 0;
    int index = 0;
    int n = (int)GetRoomCount();
    if (n > 0)
    {
        do
        {
            IRoomLayout *room = GetRoomAtIndex(index);
            if (room != 0)
            {
                if (room->IsLoadPending())
                    count = count + 1;
            }
            index = index + 1;
            n = (int)GetRoomCount();
        } while (index < n);
    }
    return count;
}

// From src/World/0x005C8C50_IAreaLayout_FindRoomById.cpp
// FUNCTION: 0x005C8C50
void *IAreaLayout::FindRoomById(int id)
{
    unsigned int count = rooms.count;
    IRoomLayout **table = rooms.GetData();
    unsigned int i;
    for (i = 0; i < count; ++i)
    {
        if (table[i] != 0 && table[i]->roomId == id)
            return table[i];
    }
    return 0;
}

// From src/World/0x005C9C10_IAreaLayout_IAreaLayout.cpp
// FUNCTION: 0x005C9C10
IAreaLayout::IAreaLayout()
    : v50(0, 0, 0), v60(0, 0, 0), b74(1), i78(0), layoutType(0), arr80(0), i84(0), v90(0, 0, 0, 1), ia0(0), ia4(0),
      fa8(0), fac(0), fb0(0), sunlightColor(Math::PointUA4f::GetOrigin()),
      sunlightCharacterColor(Math::PointUA4f::GetOrigin()), sunlightDirection(0, 0, 1), bf0(0), v100(1, 1, 1),
      v110(500, 0.1f, 0), liveAtmosphere(0), areaAtmosphere(0), rooms(0), roomBounds(EC::RoomBounds()), p4a0(0), p4a4(0)
{
}

// From src/World/0x005C9EB0_IAreaLayout_GetRoomCount.cpp
// FUNCTION: 0x005C9EB0
int IAreaLayout::GetRoomCount()
{
    return rooms.count;
}

// From src/World/0x005C9EC0_IAreaLayout_IAreaLayout.cpp
// FUNCTION: 0x005C9EC0
IAreaLayout::~IAreaLayout()
{
    Clear();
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
void *IAreaLayout::GetRoomById(int id)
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

// The out-of-range hit of a raycast's result array (0x00BF9CB0; read inline,
// like ECDynArray's default)
Math::CollisionOutputParameter g_collisionOutputParameter;
__forceinline Math::CollisionOutputParameter &HitAt(ECBase::ECDynArray<Math::CollisionOutputParameter> &hits,
                                                    unsigned int i)
{
    if (i < hits.InlineSize())
        return hits.CheckedAt(i);
    return g_collisionOutputParameter;
}

// From src/World/0x005D1E00_IAreaLayout_RoomAt.cpp
// FUNCTION: 0x005D1E00
void *IAreaLayout::RoomAt(Graphics::ISceneInstance *scene, const Math::Vector4f *point)
{
    void *room = 0;
    if (scene != 0)
    {
        Physics::IPhysicsScene *ps = static_cast<Physics::IPhysicsScene *>(scene->GetPhysicsScene(0));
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

extern const unsigned int DAT_00AF046C;

// The scalar fields read through the template: each read has its own zeroed default.
static __forceinline unsigned char ReadByteField(Gff4::StructReader &reader, unsigned int id)
{
    unsigned char value = 0;
    void *field = reader.GetTemplateView().FindFieldById(id);
    return reader.ReadByte(field, &value);
}

static __forceinline unsigned int ReadDwordField(Gff4::StructReader &reader, unsigned int id)
{
    unsigned int value = 0;
    void *field = reader.GetTemplateView().FindFieldById(id);
    return reader.ReadDword(field, &value);
}

static __forceinline float ReadFloatField(Gff4::StructReader &reader, unsigned int id)
{
    float value = 0.0f;
    void *field = reader.GetTemplateView().FindFieldById(id);
    return reader.ReadFloat(field, &value);
}

static __forceinline float ReadFloatId(Gff4::StructReader &reader, unsigned int id)
{
    float value = 0.0f;
    return reader.ReadFloatById(id, &value);
}

// NONMATCHING: 4 bytes differ; declaration-count tie: two independent stack loads (eax/ebx) at +0x672 scheduled in the other order
// FUNCTION: 0x005D1290
bool IAreaLayout::Load(void *name, int arg2)
{
    const ECBase::ECString &layout = *static_cast<const ECBase::ECString *>(name);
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
        Math::PointUA4f def(0.0f, 0.0f, 0.0f, 0.0f);
        reader.ReadVector4ById(&sunlightColor, 0xc50, &def);
    }
    {
        Math::Vector4f direction;
        reader.ReadFloatVector3(&direction, reader.GetTemplateView().FindFieldById(0xc4e),
                                Math::Vector4f(0.0f, 0.0f, 0.0f));
        sunlightDirection.v = direction.v;
    }
    if (reader.GetTemplateView().FindFieldById(0xc4d))
    {
        Math::PointUA4f def(0.0f, 0.0f, 0.0f, 0.0f);
        reader.ReadVector4ById(&sunlightCharacterColor, 0xc4d, &def);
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
                const wchar_t *label = static_cast<const wchar_t *>(room.ReadStringById(0xbd9, &labelDefault));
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
            v100.v = static_cast<Math::Vector4f *>(reader.ReadFloatVector3ById(&tmp, 0xc5d, &def.x))->v;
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
                void *field = room.GetTemplateView().FindFieldById(0xbd7);
                unsigned int id = room.ReadDword(field, &idDefault);
                int key = id;
                field = room.GetTemplateView().FindFieldById(0xbd9);
                const wchar_t *label = static_cast<const wchar_t *>(room.ReadStringPtr(field, &labelDefault));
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

// Slot 5: the exe shares this body with the other `return 0` functions (0x004137B0).
void *IAreaLayout::GetLayoutChunk()
{
    return 0;
}

// The fixed array's destructor (a jump to Core::PointerArray::Free); the linker folds every instantiation's copy into
// this one.
// FUNCTION: 0x005C8CA0 FixedArray<IRoomLayout *>::~FixedArray
