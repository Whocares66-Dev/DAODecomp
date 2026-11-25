#include "EC/ChunkManager.h"
#include "CResRef.h"
#include "ILayoutPolicy.h"

// The rooms' element, or the static default past the end (ECBase::ECStaticArray<IRoomLayout*>::s_default 0x00C326EC)
__forceinline IRoomLayout*& RoomRef(FixedArray<IRoomLayout*>& rooms, unsigned int i)
{
    if (i >= rooms.count) return ECBase::ECStaticArray<IRoomLayout*>::s_default;
    return static_cast<IRoomLayout**>(rooms.data)[i];
}

// FUNCTION: 0x005C8F90
void EC::ChunkManager::LoadInteriorRooms()
{
    if (listener4E4 != 0) {
        delete listener4E4;
    }
    listener4E4 = (ILayoutPolicy*)ILayoutPolicy::Create(4, 20.0, 120.0);
    unsigned int count = this->GetRoomCount();
    if (count > 0) {
        if (rooms.count > 0) {
            rooms.DeleteAll();
        }
        rooms.Resize(count);
        for (unsigned int key = 0; key < count; ++key) {
            int roomId = GetRoomIdOfCell(key);
            IRoomLayout* room = NewRoom(key, roomId);
            if (room != 0) {

                struct {
                    short pad;
                    CResRef filename;
                    CResRef lowered;
                } refs;

                CResRef roomName(GetRoomName(roomId));
                room->name.CopyLowered(&refs.lowered, &roomName);
                ECBase::ECString filename = GetRoomName(roomId) + L".rml";
                refs.filename.CResRef::CResRef(filename);
                room->LoadRml(&refs.filename, this);
                if (room->loadState != 3) {
                    RoomRef(rooms, key) = room;
                } else {
                    delete room;
                }
            }
        }
        BuildRoomMasks();
        layoutChunk = 0;
    } else {
        layoutChunk = 0;
    }
}