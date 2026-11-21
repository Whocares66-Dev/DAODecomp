#include "ItemMove.h"  // verified class header (tools/adopt.py)
class CClientExoApp {
public:
    void* GetItemById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;



class ItemPossessor {
public:
    void MoveItemIn(ItemMove* out, void* item);
};

class CCObject {
public:
    void EventHandler(int type, int a, int b, int c, int d);
};

#define DAOH_HAS_ItemPossessor
#include <CCPlaceable.h>

// FUNCTION: 0x0074D030
void CCPlaceable::EventHandler(int type, int a, int b, int c, int d)
{
    if (type == 0x19) {
        void* item = g_clientExoApp->GetItemById(a);
        if (item != 0) {
            int buf[0x60 / 4];
            ItemMove* move = (ItemMove*)buf;
            possessor.MoveItemIn(move, item);
            move->~ItemMove();
            return;
        }
    }
    else {
        ((CCObject*)this)->EventHandler(type, a, b, c, d);
    }
}
