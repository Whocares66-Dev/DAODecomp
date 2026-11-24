#include "CCPlaceable.h"
#include "ItemMove.h"
#include "CClientExoApp.h"

extern CClientExoApp* g_clientExoApp;

// FUNCTION: 0x0074D030
void CCPlaceable::EventHandler(int type, int a, void* data, int b, int c)
{
    if (type == 0x19) {
        CCItem* item = g_clientExoApp->GetItemById(a);
        if (item != 0) {
            MoveItemIn(item);
            return;
        }
    }
    else {
        CCObject::EventHandler(type, a, data, b, c);
    }
}
