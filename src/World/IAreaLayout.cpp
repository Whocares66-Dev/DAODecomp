#include "IAreaLayout.h"
#include "Graphics/ISceneInstance.h"
#include "Physics/IPhysicsScene.h"
#include "Math/CollisionOutputParameter.h"

// The rooms' element, or the static default past the end, as the layout's
// members read it inline (the address library's
// ECBase::ECStaticArray<IRoomLayout*>::s_default 0x00C326EC)
__forceinline IRoomLayout **RoomSlot(FixedArray<IRoomLayout *> &rooms, unsigned int i)
{
    if (i >= rooms.count)
        return &ECBase::ECStaticArray<IRoomLayout *>::s_default;
    return rooms.Data() + i;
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
extern Math::CollisionOutputParameter g_collisionOutputParameter;
__forceinline Math::CollisionOutputParameter &HitAt(ECBase::ECDynArray<Math::CollisionOutputParameter> &hits,
                                                    unsigned int i)
{
    if (i < hits.InlineSize())
        return hits.CheckedAt(i);
    return g_collisionOutputParameter;
}
// out of line in the exe (0x005B8190)
template <> std::vector<Math::CollisionOutputParameter>::~vector();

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
