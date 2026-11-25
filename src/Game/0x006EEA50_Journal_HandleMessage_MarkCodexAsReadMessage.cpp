#include <vector>
#include "ECBase/ECDynArray.h"
extern "C" void __cdecl _invalid_parameter_noinfo();

#include "Stub.h"





class CodexEntryAttr {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
};

class CodexGroup {
public:
    void* FindEntry(void* resRef);
};

class Journal {
public:
    char pad0[0xbc];
    int codexGroupsAttr[7];
    void RefreshCodexUpdated();
    bool HandleMessage_MarkCodexAsReadMessage(void* message);
};

// FUNCTION: 0x006EEA50
bool Journal::HandleMessage_MarkCodexAsReadMessage(void* message)
{
    ECBase::ECDynArray<CodexGroup*>* v = (ECBase::ECDynArray<CodexGroup*>*)((Stub*)&codexGroupsAttr)->GetAddress_0xC();
    for (unsigned int i = 0; i < v->size(); ++i) {
        if ((*v)[i] != 0) {
            void* r = (*v)[i]->FindEntry((char*)message + 4);
            if (r != 0) {
                Stub* st = (Stub*)((char*)r + 0xd4);
                *(char*)st->GetAddress_0xC() = 0;
                ((CodexEntryAttr*)st)->v9();
                break;
            }
        }
    }
    RefreshCodexUpdated();
    return true;
}
