#include "Renderer/FrameBufferEffects.h"  // verified class header (tools/adopt.py)
#include "RoomMask.h"  // verified class header (tools/adopt.py)

namespace Renderer {

}

class IRoomLayout {
public:
    virtual ~IRoomLayout();
    virtual bool IsLoaded();
    virtual void EnsureFrameBufferEffects();
    int pad0[0x25C / 4];
    Renderer::FrameBufferEffects* frameBufferEffects;
};

class CRoom {
public:
    virtual ~CRoom() {}
    bool SeesRoom(CRoom* otherRoom);
    int pad0[0x278 / 4 - 1];   // +0x04 .. +0x277 (vftable pointer at +0 is implicit)
    RoomMask mask;             // +0x278
};

struct __declspec(align(16)) TreeInstance {
    int pad[20];
    TreeInstance();
    ~TreeInstance();
};

class TreeInstanceArray {
public:
    TreeInstance* data;
    int count;
    TreeInstanceArray(unsigned int n);
    void Clear();
};

// From src/World/0x00A28550_IRoomLayout_EnsureFrameBufferEffects.cpp
// FUNCTION: 0x00A28550
void IRoomLayout::EnsureFrameBufferEffects()
{
    if (frameBufferEffects == 0) {
        frameBufferEffects = new Renderer::FrameBufferEffects(3);
    }
}

// From src/World/0x00A285D0_CRoom_SeesRoom.cpp
// FUNCTION: 0x00A285D0
bool CRoom::SeesRoom(CRoom* otherRoom)
{
    if (otherRoom != 0)
        return mask.IntersectsRoomMask(&otherRoom->mask);
    return false;
}

// From src/World/0x00A287A0_TreeInstanceArray_TreeInstanceArray.cpp
// FUNCTION: 0x00A287A0
TreeInstanceArray::TreeInstanceArray(unsigned int n)
{
    data = 0;
    count = n;
    if (n > 0) {
        data = new TreeInstance[n];
    }
}
