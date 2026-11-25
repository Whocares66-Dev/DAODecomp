#include "CCArea.h"
#include "CClientExoApp.h"

// out of line in the exe: std::vector<unsigned int>::size 0x0067D390, std::vector<?*>::push_back 0x006F1340
template<> std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;
template<> void std::vector<void*>::push_back(void* const& value);

// the found iterator copied member by member out of TryFind's returned temporary (the exe reads its words through the
// returned pointer and the flag as a byte)
static __forceinline void CopyIterator(CCArea::DoorMap::Iterator& to, const CCArea::DoorMap::Iterator& from)
{
    to.it = from.it;
    to.valid = from.valid;
}

// FUNCTION: 0x00685100
void CCArea::GetDoorsBetweenRooms(unsigned int roomA, unsigned int roomB, std::vector<void*>* outDoors)
{
    unsigned int lo;
    unsigned int hi;
    if (roomA <= roomB) {
        lo = roomA;
        hi = roomB;
    } else {
        lo = roomB;
        hi = roomA;
    }
    std::pair<unsigned int, unsigned int> key(lo, hi);
    DoorMap::Iterator found;
    CopyIterator(found, doorsBetweenRooms.TryFind(key));
    if (!found.valid) {
        return;
    }
    ECBase::ECDynArray<unsigned int>* doors = doorsBetweenRooms.ValuePtr(found);
    for (unsigned int idx = 0; idx < doors->size(); ++idx) {
        void* door = g_clientExoApp->GetPlaceableById((*doors)[idx]);
        if (door != 0) {
            outDoors->push_back(door);
        }
    }
}
