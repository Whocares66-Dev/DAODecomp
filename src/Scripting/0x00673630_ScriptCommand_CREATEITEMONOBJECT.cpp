#include <windows.h>
#include <ItemPossessor.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    ~wstring();
};
template<class T> class vector {
public:
    int unk0;
    T* begin;
    T* end;
    T* cap;
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    T* At(unsigned int i);
};
}

class CVirtualMachine {
public:
    int StackPopResource(std::wstring* out);
    int StackPopObject(unsigned int* out);
    int StackPopInteger(int* out);
    int StackPopString(std::wstring* out);
    int StackPushObject(int value);
};

class CResRef {
public:
    int data[17];
    CResRef(std::wstring* wstring);
};

namespace SmartData {
class Attribute {
public:
    int pad0[3];
    int unkC;
    int Get();
};
}

class CCItem {
public:
    int unk0;
    SmartData::Attribute objectId;
    int pad14[(0x4b0 - 0x14) / 4];
    bool unk4B0;
    static bool CreateItemsFromTemplate(CResRef* resref, std::wstring* tag, int stackSize, std::vector<CCItem*>* outItems);
};

class CCObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void* ReturnZero_24();
    void SetObjectInteractive(unsigned char value);
};

class CClientExoApp {
public:
    ItemPossessor* GetItemPossessorById(unsigned int id);
    CCObject* GetObjectById(unsigned int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;
extern unsigned int g_inventoryFlags;
extern int DAT_00B5940C;
struct InventoryFlagsGuard {
    unsigned int saved;
    __forceinline InventoryFlagsGuard(unsigned int bits) : saved(g_inventoryFlags) { g_inventoryFlags |= bits; }
    __forceinline ~InventoryFlagsGuard() { g_inventoryFlags = saved; }
};

class ScriptCommand {
public:
    int CREATEITEMONOBJECT(int, int);
    CCItem** VectorBackOrDefault();
    int unk0;
    int mode;
};

// FUNCTION: 0x00673630
int ScriptCommand::CREATEITEMONOBJECT(int, int argc)
{
    int args[4];
    int result;
    std::wstring resName;
    if (g_pVirtualMachine->StackPopResource(&resName) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject((unsigned int*)&args[2]) == 0)
        return -639;
    args[0] = 1;
    if (g_pVirtualMachine->StackPopInteger(&args[0]) == 0)
        return -639;
    std::wstring tag;
    if (g_pVirtualMachine->StackPopString(&tag) == 0)
        return -639;
    args[1] = 0;
    if (g_pVirtualMachine->StackPopInteger(&args[1]) == 0)
        return -639;
    args[3] = 1;
    if (argc >= 6 && g_pVirtualMachine->StackPopInteger(&args[3]) == 0)
        return -639;
    result = DAT_00B5940C;
    if (mode == 1 && args[0] > 0) {
        ItemPossessor* p = g_clientExoApp->GetItemPossessorById(args[2]);
        if (p != 0) {
            std::vector<CCItem*> bc(0);
            bool created;
            { CResRef item(&resName); created = CCItem::CreateItemsFromTemplate(&item, &tag, args[0], &bc); }
            if (created) {
                for (unsigned int i = 0; i < (bc.begin == 0 ? 0 : (unsigned int)(bc.end - bc.begin)); ++i) {
                    bool interactive = args[3] != 0;
                    CCItem** e = reinterpret_cast<ECBase::ECDynArray<CCItem*>*>(&bc)->At(i);
                    (*e)->unk4B0 = interactive;
                }
                unsigned int bits = 0x10;
                if (args[1] != 0) bits = 0x14;
                InventoryFlagsGuard flags(bits);
                p->MoveItemListIn(&bc);
                CCItem* last = *reinterpret_cast<ScriptCommand*>(&bc)->VectorBackOrDefault();
                result = last->objectId.Get();
                CCObject* obj = g_clientExoApp->GetObjectById(args[2]);
                if (obj != 0 && obj->ReturnZero_24() != 0)
                    obj->SetObjectInteractive(1);
            }

        }
    }
    if (g_pVirtualMachine->StackPushObject(result) == 0)
        return -638;
    return 0;
}
