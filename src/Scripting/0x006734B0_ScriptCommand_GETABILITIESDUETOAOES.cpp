#include "ScriptArray.h"  // verified class header (tools/adopt.py)

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase { template<class T> class ECDynArray { public: static T s_default; }; }
namespace std {
template<> class vector<unsigned int> {
public:
    int unk0;
    unsigned int* first;
    unsigned int* last;
    unsigned int* end;
    vector(unsigned int);
    unsigned int size();
    __forceinline unsigned int count() const {
        return first == 0 ? 0 : static_cast<unsigned int>(last - first);
    }
    __forceinline unsigned int& operator[](unsigned int i) {
        if (!(i < count()))
            _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline unsigned int& at(unsigned int i) {
        if (i < count())
            return (*this)[i];
        return ECBase::ECDynArray<unsigned int>::s_default;
    }
    void push_back(const unsigned int& v);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* id);
    int StackPushArray(ScriptArray* param);
};

class CCAreaOfEffectObject {
public:
    char pad0[0x4d4];
    unsigned int abilityId;
};

class CCCreature {
public:
    char pad0[0xba8];
    std::vector<unsigned int> triggerSet;
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
    CCAreaOfEffectObject* GetAreaOfEffectObjectById(unsigned int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETABILITIESDUETOAOES(int, int);
};

// FUNCTION: 0x006734B0
int ScriptCommand::GETABILITIESDUETOAOES(int, int)
{
    unsigned int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    CCCreature* creature = g_clientExoApp->GetCreatureById(id);

    std::vector<unsigned int> list(0);
    if (creature != 0) {
        creature = (CCCreature*)((char*)creature + 0xba8);
        if (creature != 0) {
            unsigned int i; i = 0;
            if (i < ((std::vector<unsigned int>*)creature)->size()) {
                do {
                    const unsigned* element = &((std::vector<unsigned int>*)creature)->at(i);
                    CCAreaOfEffectObject* aoe = g_clientExoApp->GetAreaOfEffectObjectById(*element);
                    unsigned int ability;
                    if (aoe != 0 && (ability = aoe->abilityId) != 0)
                        list.push_back(ability);
                    ++i;
                } while (i < (unsigned int)((std::vector<unsigned int>*)creature)->size());
            }
        }
    }
    ScriptArray* param = new ScriptArray(&list);
    if (g_pVirtualMachine->StackPushArray(param) == 0)
        return -638;
    if (param != 0)
        delete param;
    return 0;
}
