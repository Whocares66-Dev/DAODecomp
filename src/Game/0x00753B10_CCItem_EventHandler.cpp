// Candidate for 0x00753B10 CCItem::EventHandler.
#include <ItemMove.h>

// the item as this function sees it (include/CCItem.h has the class: on it the compiler keeps `type` in another register)
#define V(n) virtual void v##n();
#define V10(n) V(n##0) V(n##1) V(n##2) V(n##3) V(n##4) V(n##5) V(n##6) V(n##7) V(n##8) V(n##9)
class CCItem { public: V10(0) V10(1) V10(2) V10(3) V10(4) V10(5) V10(6) V10(7) V10(8) V10(9) V(100) V(101) virtual void ForScript_DestroyObject(int); };
#undef V10
#undef V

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
