#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace ECBase {
struct AddInRecord {
    char pad0[0x1c];
    ECString name;
    char pad1[0x2a4 - 0x1c - sizeof(ECString)];
};

template<class T>
class ECDynArray {
public:
    int unk0;
    AddInRecord* volatile begin;
    AddInRecord* end;
    unsigned int GetCount();
    __forceinline int Size() { AddInRecord* p = begin; return p == 0 ? 0 : end - p; }
    static char s_default[];
};
}

class AddInsManager {
public:
    void* Find(void* uid);
};

// FUNCTION: 0x005EF3A0
void* AddInsManager::Find(void* uid)
{
    ECBase::ECDynArray<ECBase::AddInRecord>* arr = (ECBase::ECDynArray<ECBase::AddInRecord>*)this;
    void* result = 0;
    unsigned int i = 0;
    if (arr->GetCount() > 0) {
        do {
            if (result != 0) {
                break;
            }
            ECBase::AddInRecord* e = (i < (unsigned)arr->Size())
                ? arr->begin + i
                : (ECBase::AddInRecord*)ECBase::ECDynArray<ECBase::AddInRecord>::s_default;
            if (e->name.EqualsNoCase((ECBase::ECString*)uid)) {
                result = (i < (unsigned)arr->Size())
                    ? (void*)(arr->begin + i)
                    : (void*)ECBase::ECDynArray<ECBase::AddInRecord>::s_default;
            }
            i = i + 1;
        } while (i < arr->GetCount());
    }
    return result;
}



