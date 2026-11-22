#include "ScriptArray.h"
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<> class vector<unsigned long> {
public:
    int pad;
    unsigned long* first;
    unsigned long* last;
    unsigned long* end;
    vector(unsigned int count);
    void resize(unsigned int newSize);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    __forceinline unsigned int size() const
    {
        return first == 0 ? 0 : static_cast<unsigned int>(last - first);
    }
    __forceinline unsigned long& checked(unsigned i)
    {
        if (!(i < size()))
            _invalid_parameter_noinfo();
        return first[i];
    }
};
template<> class vector<unsigned int> {
public:
    int pad;
    unsigned int* first;
    unsigned int* last;
    unsigned int* end;
    vector(unsigned int count);
    void resize(unsigned int newSize);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    __forceinline unsigned int size() const
    {
        return first == 0 ? 0 : static_cast<unsigned int>(last - first);
    }
    __forceinline unsigned int& checked(unsigned i)
    {
        if (!(i < size()))
            _invalid_parameter_noinfo();
        return first[i];
    }
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
};
}

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPopInteger(int* value);
    int StackPushArray(ScriptArray* param);
};

extern CVirtualMachine* g_pVirtualMachine;

class CCCreatureStats {
public:
    void GetAbilityList(std::vector<unsigned long>* abilities, int a, int b);
};

class CCCreature {
public:
    CCCreatureStats* GetStats();
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETABILITYLIST(int, int);
};

// FUNCTION: 0x00673080
int ScriptCommand::GETABILITYLIST(int, int)
{
    unsigned int objId = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    int a = 0;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return -639;
    int b = 0;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return -639;
    CCCreature* creature = g_clientExoApp->GetCreatureById(objId);
    std::vector<unsigned long> abilities(0);
    if (creature) {
        CCCreatureStats* stats = creature->GetStats();
        if (stats)
            stats->GetAbilityList(&abilities, a, b);
    }
    std::vector<unsigned int> scriptValues(0);
    scriptValues.resize(abilities.size());
    for (unsigned int i = 0; i < abilities.size(); ++i) {
        unsigned long& ability = i < abilities.size()
            ? abilities.checked(i)
            : ECBase::ECDynArray<unsigned long>::s_default;
        unsigned int* dst;
        if (i < scriptValues.size())
            dst = &scriptValues.checked(i);
        else
            dst = reinterpret_cast<unsigned int*>(&ECBase::ECDynArray<int>::s_default);
        *dst = static_cast<unsigned int>(ability);
    }
    ScriptArray* param = new ScriptArray(&scriptValues);
    if (g_pVirtualMachine->StackPushArray(param) == 0)
        return -638;
    delete param;
    return 0;
}
