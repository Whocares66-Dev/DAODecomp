#include "CCArea.h"
#include "CCObject.h"

// out of line (0x006F1340)
namespace std { template<> void vector<unsigned int>::push_back(const unsigned int& value); }

CCObject* __stdcall GetCCObjectById(unsigned int objectId);  // 0x0067AE90: the game object's vftable slot 6 (as CCObject)

// FUNCTION: 0x00682450
void CCArea::AddToObjectLists(volatile unsigned int objectId)
{
    unsigned int id = objectId;
    CCObject* obj = GetCCObjectById(id);
    if (obj != 0) {
        switch (obj->objectType) {
        case 6:
        case 7:
        case 9:
            AddToMobileObjectList(id);
            break;
        case 5:
        case 8:
        case 10:
        case 12:
        case 13:
        case 15:
            AddToStaticObjectList(id);
            break;
        default:
            break;
        }
        // one stack slot holds the x and then the index the search writes
        union { float x; unsigned int index; } slot;
        slot.x = obj->position.x;
        if (FindObjectIndexByX(&slot.index, slot.x) != 0) {
            objectIds.InsertAt(*(unsigned int*)&objectId, slot.index);
            return;
        }
        objectIds.push_back(*(unsigned int*)&objectId);
    }
}
