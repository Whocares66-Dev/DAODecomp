// Candidate for 0x007A68F0 CSSubActionHandler::PickUpItem.

// Supply the non-layout object accessor omitted from the shared header.
#define GetFlag GetObject(unsigned int index); int GetFlag
#include "SubAction.h"  // verified class header (tools/adopt.py)
#undef GetFlag
#include "ItemPossessor.h"  // verified class header (tools/adopt.py)
#include "ItemMove.h"
#undef GetObject

typedef void *(__thiscall *VFn)(void *);
typedef int (__thiscall *IFn)(void *);

class CClientExoApp {
public:
    void *GetItemById(unsigned int id);
};

extern CClientExoApp *g_clientExoApp;

class CCObject {
public:
    static void __cdecl AddPlayAnimationSubAction(void *owner, int a, int b, int c, int d, int e, int f);
};

class CSSubActionHandler {
public:
    int PickUpItem(void *subAction, void *owner);
};

// FUNCTION: 0x007A68F0
int CSSubActionHandler::PickUpItem(void *subAction, void *owner)
{
    CDataArrays *arrays = ((SubAction *)subAction)->data;
    unsigned int id = arrays->GetObject(0);
    arrays->GetObject(1);
    int flag = arrays->GetFlag(0);
    void *item = g_clientExoApp->GetItemById(id);
    void *piVar3 = ((VFn *)*(void **)owner)[4](owner);
    if (piVar3 != 0) {
        int r = ((IFn *)*(void **)piVar3)[0x74](piVar3);
        if (r != 1 && item != 0 && *(int *)((char *)item + 0x448) == -1) {
            if (flag == 0) {
                CCObject::AddPlayAnimationSubAction(owner, 0xffff, 1, 0, 0, -1, 0);
                arrays->SetFlag(0, 1);
                return 0;
            }
            ItemPossessor *poss = (ItemPossessor *)((char *)piVar3 + 0x440);
            __declspec(align(16)) int moveBuf[0x18];
            ItemMove *move = (ItemMove *)moveBuf;
            // Explicit return storage for the shared declaration's value result.
            typedef char *(ItemPossessor::*MoveItemInABI)(ItemMove *, void *);
            char c = *(poss->*reinterpret_cast<MoveItemInABI>(&ItemPossessor::MoveItemIn))(move, item);
            move->~ItemMove();
            return (int)(c != 0) * 2 - 1;
        }
    }
    return -3;
}
