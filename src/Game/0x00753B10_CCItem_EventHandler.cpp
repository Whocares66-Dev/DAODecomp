// Candidate for 0x00753B10 CCItem::EventHandler.
#include <ItemMove.h>

class CClientExoApp {
public:
    int GetCreatureById(unsigned int id);
    void* GetItemPossessorById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

namespace SmartData {
class Attribute {
public:
    int pad[4];
    __declspec(noinline) int Get() { return pad[0]; }
};
}

// The shared declarations expose only the portions used by ItemMove.
namespace {
class ItemLocation : public ::ItemLocation {
public:
    void RemoveItemFromItsLocation_stdcall(void* out, void* item, int count);
};
typedef ItemLocation ItemLocationEventHandler;
}

class CCObject {
public:
    void EventHandler(int type, int a, int b, int c, int d);
};

class CCItemEventHandler : public CCItem {
public:
    virtual void v50();
    virtual void vf19C(); virtual void vf1A0(); virtual void vf1A4(); virtual void vf1A8();
    virtual void vf1AC(); virtual void vf1B0(); virtual void vf1B4(); virtual void vf1B8();
    virtual void vf1BC(); virtual void vf1C0(); virtual void vf1C4(); virtual void vf1C8();
    virtual void SetStackSize(int size);
    void EventHandler(int type, int a, int b, int c, int d);
    char pad0[0x2BC - 4];
    unsigned char destroyable2BC;
    char pad1[0x448 - 0x2BD];
    unsigned int objectId448;
    char pad2[0x5F0 - 0x44C];
    SmartData::Attribute stackSize;
};

// FUNCTION: 0x00753B10
void CCItemEventHandler::EventHandler(int type, int a, int b, int c, int d)
{
    if (type == 0x10) {
        g_clientExoApp->GetCreatureById(objectId448);
        if (1 < stackSize.Get()) {
            SetStackSize(stackSize.Get() - 1);
        } else {
            ForScript_DestroyObject(0);
        }
    }
    else if (type == 0xb) {
        if (destroyable2BC != 0) {
            void* loc = g_clientExoApp->GetItemPossessorById(objectId448);
            if (loc != 0) {
                int buf[0x60 / 4];
                ItemMove* move = (ItemMove*)buf;
                ((ItemLocationEventHandler*)loc)->RemoveItemFromItsLocation_stdcall(move, this, -1);
                move->~ItemMove();
            }
        }
    }
    ((CCObject*)this)->CCObject::EventHandler(type, a, b, c, d);
}
