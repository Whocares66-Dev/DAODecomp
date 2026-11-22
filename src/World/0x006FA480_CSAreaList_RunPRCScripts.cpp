// Candidate for 0x006FA480 CSAreaList::RunPRCScripts

#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace ECBase {


template <class T>
class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    int unkC;
    int size() const { return first == 0 ? 0 : last - first; }
    T& operator[](unsigned i) { return i < (unsigned)size() ? first[i] : s_default; }
    static T s_default;
};
}

class CClientExoApp {
public:
    int GetControlledCreatureId();
};

class CVirtualMachine {
public:
    void RunScript(const ECBase::ECString& script, int objectId, int a, int b);
};

extern CClientExoApp* g_clientExoApp;
extern CVirtualMachine* g_pVirtualMachine;

class CSAreaList {
public:
    char pad0[0xcc];
    ECBase::ECDynArray<ECBase::ECString> prcScripts;

    void RunPRCScripts();
};

// FUNCTION: 0x006FA480
void CSAreaList::RunPRCScripts()
{
    int count = prcScripts.size();
    int controlled = -1;
    if (g_clientExoApp != 0) {
        controlled = g_clientExoApp->GetControlledCreatureId();
    }
    for (unsigned i = 0; (int)i < count; ++i) {
        ECBase::ECString* s;
        if (i < (unsigned)prcScripts.size()) {
            s = &prcScripts.first[i];
        } else {
            s = &ECBase::ECDynArray<ECBase::ECString>::s_default;
        }
        g_pVirtualMachine->RunScript(*s, controlled, 1, 0x50);
    }
}
