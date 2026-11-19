// Candidate for 0x00753B10 CCItem::EventHandler.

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

class ItemMove {
public:
    int pad0[0x54 / 4];
    ~ItemMove() throw();
};

class ItemLocation {
public:
    void RemoveItemFromItsLocation_stdcall(void* out, void* item, int count);
};

class CCObject {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6C();
    virtual void vf70(); virtual void vf74(); virtual void vf78(); virtual void vf7C();
    virtual void vf80(); virtual void vf84(); virtual void vf88(); virtual void vf8C();
    virtual void vf90(); virtual void vf94(); virtual void vf98(); virtual void vf9C();
    virtual void vfA0(); virtual void vfA4(); virtual void vfA8(); virtual void vfAC();
    virtual void vfB0(); virtual void vfB4(); virtual void vfB8(); virtual void vfBC();
    virtual void vfC0(); virtual void vfC4();
    virtual void EventHandler(int type, int a, int b, int c, int d);
    virtual void vfCC(); virtual void vfD0(); virtual void vfD4(); virtual void vfD8();
    virtual void vfDC(); virtual void vfE0(); virtual void vfE4(); virtual void vfE8();
    virtual void vfEC(); virtual void vfF0(); virtual void vfF4(); virtual void vfF8();
    virtual void vfFC(); virtual void vf100(); virtual void vf104(); virtual void vf108();
    virtual void vf10C(); virtual void vf110(); virtual void vf114(); virtual void vf118();
    virtual void vf11C(); virtual void vf120(); virtual void vf124(); virtual void vf128();
    virtual void vf12C(); virtual void vf130(); virtual void vf134(); virtual void vf138();
    virtual void vf13C(); virtual void vf140(); virtual void vf144(); virtual void vf148();
    virtual void vf14C(); virtual void vf150(); virtual void vf154(); virtual void vf158();
    virtual void vf15C(); virtual void vf160(); virtual void vf164(); virtual void vf168();
    virtual void vf16C(); virtual void vf170(); virtual void vf174(); virtual void vf178();
    virtual void vf17C(); virtual void vf180(); virtual void vf184(); virtual void vf188();
    virtual void vf18C(); virtual void vf190(); virtual void vf194();
    virtual void ForScript_DestroyObject(int param_1);
    virtual void vf19C(); virtual void vf1A0(); virtual void vf1A4(); virtual void vf1A8();
    virtual void vf1AC(); virtual void vf1B0(); virtual void vf1B4(); virtual void vf1B8();
    virtual void vf1BC(); virtual void vf1C0(); virtual void vf1C4(); virtual void vf1C8();
    virtual void SetStackSize(int size);
};

class CCItem : public CCObject {
public:
    virtual void EventHandler(int type, int a, int b, int c, int d);
    char pad0[0x2BC - 4];
    unsigned char destroyable2BC;
    char pad1[0x448 - 0x2BD];
    unsigned int objectId448;
    char pad2[0x5F0 - 0x44C];
    SmartData::Attribute stackSize;
};

// FUNCTION: 0x00753B10
void CCItem::EventHandler(int type, int a, int b, int c, int d)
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
                ((ItemLocation*)loc)->RemoveItemFromItsLocation_stdcall(move, this, -1);
                move->~ItemMove();
            }
        }
    }
    CCObject::EventHandler(type, a, b, c, d);
}
