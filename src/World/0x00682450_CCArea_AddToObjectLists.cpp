// Candidate for 0x00682450 CCArea::AddToObjectLists.

struct CCObject {
    int pad0[5];
    unsigned char objectType;   // +0x14
    int pad1[(0x120 - 0x18) / 4];
    float x;                    // +0x120
};

void* __stdcall GetCCObjectById(unsigned int objectId);

namespace ECBase {
template<class T>
class ECDynArray {
public:
    void InsertAt(T* value, unsigned int index);
    void push_back(T* value);
};
}

class CCArea {
public:
    int pad0[0x690 / 4];
    ECBase::ECDynArray<void*> objectIds;

    void AddToStaticObjectList(unsigned int id);
    void AddToMobileObjectList(unsigned int objectId);
    int FindObjectIndexByX(unsigned int* outIndex, float x);
    void AddToObjectLists(unsigned int objectId);
};

// FUNCTION: 0x00682450
void CCArea::AddToObjectLists(volatile unsigned int objectId)
{
    float x;
    unsigned int id = objectId;
    CCObject* obj = (CCObject*)GetCCObjectById(id);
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
        x = obj->x;
        if (FindObjectIndexByX((unsigned int*)&x, x) != 0) {
            objectIds.InsertAt((void**)&objectId, *(unsigned int*)&x);
            return;
        }
        objectIds.push_back((void**)&objectId);
    }
}
