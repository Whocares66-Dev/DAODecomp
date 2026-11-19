#include <windows.h>

namespace std {
class wstring {
public:
    char pad[0x1c];
    wstring();
    ~wstring();
};
}

class Stub {
public:
    void* GetAddress_0xC();
};

class ItemTemplate {
public:
    static void ReadDisplay(void* a, void* b, void* c, void* d, void* e);
};

class AbilityInstance {
public:
    static void __stdcall ReadItemDisplay(void* abilityInstance, void* itemTemplate);
};

// FUNCTION: 0x0062A1B0
void __stdcall AbilityInstance::ReadItemDisplay(void* abilityInstance, void* itemTemplate)
{
    char out[4];
    std::wstring text;
    ItemTemplate::ReadDisplay(itemTemplate,
        ((Stub*)((char*)abilityInstance + 0xf0))->GetAddress_0xC(),
        ((Stub*)((char*)abilityInstance + 0x140))->GetAddress_0xC(),
        &text, &out);
}
