#include "../../include/IAreaLayout.h"

// From src/World/0x005C81D0_IAreaLayout_UnloadRooms.cpp
// FUNCTION: 0x005C81D0
void IAreaLayout::UnloadRooms()
{
    int index = 0;
    int count = (int)GetRoomCount();
    if (count > 0) {
        do {
            IRoomLayout* room = (IRoomLayout*)GetRoomAtIndex(index);
            if (room != 0)
                room->vf20(this, 1);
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
    if (n > 0) {
        do {
            IRoomLayout* room = (IRoomLayout*)GetRoomAtIndex(index);
            if (room != 0) {
                if (room->vf74())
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
void* IAreaLayout::FindRoomById(int id)
{
    unsigned int count = rooms.count;
    IRoomLayout** table = rooms.GetItems();
    unsigned int i;
    for (i = 0; i < count; ++i) {
        if (table[i] != 0 && table[i]->roomId == id)
            return table[i];
    }
    return 0;
}

// From src/World/0x005C9C10_IAreaLayout_IAreaLayout.cpp
// FUNCTION: 0x005C9C10
IAreaLayout::IAreaLayout() : f50(0),f54(0),f58(0),f60(0),f64(0),f68(0),b74(1),i78(0),i7c(0),i80(0),i84(0),f90(0),f94(0),f98(0),f9c(1),ia0(0),fa8(0),fac((ia4=0,0)),fb0(0),sunlightColor(Math::PointUA4f::GetOrigin()),sunlightCharacterColor(Math::PointUA4f::GetOrigin()),fe0(0),fe4(0),fe8(1),bf0(0),f100(1),f104(1),f108(1),f110(500),f114(0.1f),f118(0),liveAtm(0),areaAtm(0),rooms(0),rbm45c(EC::RoomBounds()),p4a0(0),p4a4(0) {}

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
    if (this->rooms.count > 0) {
        this->rooms.DeleteAll();
    }
    if (this->arr80 != 0) {
        delete[] this->arr80;
        this->arr80 = 0;
    }
    if (this->p4a0 != 0) {
        operator delete(this->p4a0);
        this->p4a0 = 0;
        this->p4a4 = 0;
    }
}

// From src/World/0x005CFAC0_IAreaLayout_GetRoomAtIndex.cpp
// FUNCTION: 0x005CFAC0
IRoomLayout* IAreaLayout::GetRoomAtIndex(int index)
{
    IRoomLayout* result = 0;
    if (index < (int)rooms.size())
        result = rooms[index];
    return result;
}

// From src/World/0x005CFAF0_IAreaLayout_GetRoomById.cpp
// FUNCTION: 0x005CFAF0
void* IAreaLayout::GetRoomById(int id)
{
    unsigned int count = rooms.count;
    unsigned int i = 0;
    if (count > 0) {
        do {
            IRoomLayout** p;
            if (i >= count)
                p = &ECBase::ECStaticArray<IRoomLayout*>::s_default;
            else
                p = rooms + i;
            if (*p != 0) {
                IRoomLayout** q;
                if (i >= count)
                    q = &ECBase::ECStaticArray<IRoomLayout*>::s_default;
                else
                    q = rooms + i;
                if ((*q)->roomId == id)
                    goto found;
            }
            i = i + 1;
        } while (i < count);
    }
    return 0;
found:
    IRoomLayout** r;
    if (i >= count)
        r = &ECBase::ECStaticArray<IRoomLayout*>::s_default;
    else
        r = rooms + i;
    return *r;
}

// From src/World/0x005D1E00_IAreaLayout_RoomAt.cpp
// FUNCTION: 0x005D1E00
void* IAreaLayout::RoomAt(Graphics::ISceneInstance* scene, Math::Vec3* point)
{
    void* room = 0;
    if (scene != 0) {
        Physics::IPhysicsScene* ps = scene->GetPhysicsScene(0);
        if (ps != 0) {
            float tz = point->z;
            float ty = point->y;
            Math::Vec4 origin;
            origin.x = point->x;
            origin.y = ty;
            origin.z = tz + 2.0;
            Math::Vec4 dir;
            dir.x = 0.0f;
            dir.y = 0.0f;
            dir.z = -1.0f;
            std::vector<Math::CollisionOutputParameter> results(0);
            ps->RaycastAllRay(&results, &origin, &dir, 0x20, 0);
            if (results.size() != 0) {
                for (unsigned i = 0; i < results.size(); ++i) {
                    int id = results[i].GetId();
                    if (id != -1) {
                        if (!results[i].IsFlag()) {
                            room = GetRoomById(id);
                            if (room) return room;
                        }
                    }
                }
            }
        }
    }
    return GetLayoutChunk();
}
