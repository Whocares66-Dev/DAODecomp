#include "ItemPossessor.h"  // verified class header (tools/adopt.py)
#include "ItemMove.h"
class CClientExoApp {
public:
    void* GetItemById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class CCObject {
public:
    void EventHandler(int type, int a, int b, int c, int d);
};

#include <CCPlaceable.h>

// FUNCTION: 0x0074D030
void CCPlaceable::EventHandler(int type, int a, int b, int c, int d)
{
    if (type == 0x19) {
        void* item = g_clientExoApp->GetItemById(a);
        if (item != 0) {
            ((ItemPossessor*)slot_440)->MoveItemIn(item);
            return;
        }
    }
    else {
        ((CCObject*)this)->EventHandler(type, a, b, c, d);
    }
}
