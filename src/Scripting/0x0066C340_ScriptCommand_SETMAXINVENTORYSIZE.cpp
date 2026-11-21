class CVirtualMachine {
public:
    int StackPopInteger(int* out);
    int StackPopObject(int* out);
};

extern CVirtualMachine* g_pVirtualMachine;

namespace SmartData {
template<class T> class IndexedPointerMemberLookup;
class InternalStorage;
class ObserverNotification;

template<class T, class Lookup, class Storage, class Notification>
class Attribute {
public:
    int pad0[3];
    T value;

    __declspec(noinline) const T& Get() const { return value; }
};
}

class ListItemLocation {
public:
    void SetMaxInventorySize(int maxSize);
};

class Backpack : public ListItemLocation {};

class Inventory {
public:
    int pad0[2];
    SmartData::Attribute<Backpack*, SmartData::IndexedPointerMemberLookup<Backpack>,
        SmartData::InternalStorage, SmartData::ObserverNotification> backpack;
};

class CCCreature {
public:
    char pad0[0xbf0];
    SmartData::Attribute<Inventory*, SmartData::IndexedPointerMemberLookup<Inventory>,
        SmartData::InternalStorage, SmartData::ObserverNotification> inventory;
};

class CClientExoApp {
public:
    int GetControlledCreatureId();
    CCCreature* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    static int __stdcall SETMAXINVENTORYSIZE(int, int);
};

#define MINIMUM(a, b) ((a) < (b) ? (a) : (b))
#define MAXIMUM(a, b) ((a) > (b) ? (a) : (b))

// FUNCTION: 0x0066C340
int __stdcall ScriptCommand::SETMAXINVENTORYSIZE(int, int)
{
    int size = 0;
    if (!g_pVirtualMachine->StackPopInteger(&size))
        return -639;
    int creature = -1;
    if (!g_pVirtualMachine->StackPopObject(&creature))
        return -639;
    if (creature == -1)
        creature = g_clientExoApp->GetControlledCreatureId();
    size = MAXIMUM(MINIMUM(size, 125), 1);
    CCCreature* obj = g_clientExoApp->GetCreatureById(creature);
    if (obj) {
        Backpack* backpack = obj->inventory.Get()->backpack.Get();
        if (backpack)
            backpack->SetMaxInventorySize(size);
    }
    return 0;
}
