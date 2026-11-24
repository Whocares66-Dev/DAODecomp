#include <LocString.h>


class Stub {
public:
    int pad[10];
    void* GetAddress_0xC();
};

namespace Eclipse {
class GroupedInputMappings {
public:
    class GroupedInputs {
    public:
        char pad0[0xa0];
        Stub f_a0;
        Stub f_c8;
    };
    GroupedInputs* GetAction(ECBase::ECString key);
    void* GetKeyText(const ECBase::ECString& name);
};
}

// FUNCTION: 0x00894710
void* Eclipse::GroupedInputMappings::GetKeyText(const ECBase::ECString& name)
{
    GroupedInputs* g = GetAction(name);
    void* p = g->f_a0.GetAddress_0xC();
    if (*(int*)((char*)p + 0x14) == 0) {
        p = g->f_c8.GetAddress_0xC();
        if (*(int*)((char*)p + 0x14) == 0) {
            static ECBase::ECString s_noKeyMappedText(*(const ECBase::ECString*)LocString(0x61727).GetText());
            p = &s_noKeyMappedText;
        }
    }
    return p;
}
