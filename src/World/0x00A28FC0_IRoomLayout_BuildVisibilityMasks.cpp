#include <string.h>
#include "RoomMask.h"
#include "IAreaLayout.h"

// The shared room declaration covers the prefix of this object's layout.
class RoomVisibility : public IRoomLayout {
public:
    char pad18[0xB0 - 0x18];
    std::vector<int> visibilityList; // +0xB0; first is at +0xB4
    char padC0[0x278 - 0xC0];
    RoomMask masks; // +0x278
    void BuildVisibilityMasks(IAreaLayout* area);
};

__forceinline int* VisibilityData(std::vector<int>& list)
{
    if (list.size() > 0) {
        int* ptr = list.first;
        if (!(ptr <= list.last)) _invalid_parameter_noinfo();
        if (!(ptr < list.last)) _invalid_parameter_noinfo();
        return ptr;
    } else return 0;
}

__forceinline int RoomIndex(IRoomLayout* room)
{
    typedef int (__thiscall *IndexMethod)(IRoomLayout*);
    return reinterpret_cast<IndexMethod>((*reinterpret_cast<void***>(room))[9])(room);
}

// FUNCTION: 0x00A28FC0
void RoomVisibility::BuildVisibilityMasks(IAreaLayout* param_1)
{
    if (param_1 != 0) {
        unsigned int uVar4;
        if (visibilityList.first == 0) uVar4 = 0;
        else uVar4 = visibilityList.last - visibilityList.first;
        int* base = VisibilityData(visibilityList);
        RoomMask* rb = &masks;
        int iVar2 = RoomIndex(this);
        rb->SetOwn(iVar2);
        unsigned int uVar6 = 0;
        if (uVar4 > 0) {
            do {
                IRoomLayout* piVar3 = static_cast<IRoomLayout*>(param_1->GetRoomById(base[uVar6]));
                if (piVar3 != 0) {
                    int iVar2b = RoomIndex(piVar3);
                    struct { Bits4 mask; } storage;
                    Bits4& tmp = storage.mask;
                    typedef Bits4* (__stdcall *StaticFromIndex)(Bits4*, int);
                    typedef Bits4* (__thiscall *MemberFromIndex)(RoomMask*, Bits4*, int);
                    reinterpret_cast<MemberFromIndex>(static_cast<StaticFromIndex>(&RoomMask::FromIndex))(rb, &tmp, iVar2b);
                    Bits4* vb = &rb->own;
                    vb->a = vb->a | tmp.a;
                    vb->b = vb->b | tmp.b;
                    vb->c = vb->c | tmp.c;
                    vb->d = vb->d | tmp.d;
                }
                uVar6 = uVar6 + 1;
            } while (uVar6 < uVar4);
        }
    }
    else {
        memset(&masks.vis, -1, 16);
        memset(&masks.own, -1, 16);
    }
}
