#include "ClientScriptCommand.h"
#include <windows.h>

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* unkC;
    __forceinline unsigned size() const { return first == 0 ? 0 : (unsigned)(last-first); }
    __forceinline T& operator[](unsigned index) {
        if (!(index < size())) _invalid_parameter_noinfo();
        return first[index];
    }
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    __forceinline T& operator[](unsigned index) {
        if (index < this->size()) return std::vector<T>::operator[](index);
        return s_default;
    }
};
template<class T> T ECDynArray<T>::s_default;
}

class CCParty {
public:
    int pad0[0x234/4];
    ECBase::ECDynArray<unsigned int> activePartyIds;
};

class CClientExoApp {
public:
    CCParty* GetParty();
};

class CVirtualMachine {
public:
    int StackPopInteger(int* out);
    int StackPushObject(int value);
};

extern CVirtualMachine* g_VirtualMachine;
extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x006D8780
int ClientScriptCommand::GETCONTROLLEDCHARACER(int commandId, int argumentCount)
{
    unsigned value = 0xffffffff;
    int index;
    if (g_VirtualMachine->StackPopInteger(&index) == 0)
        return -0x27f;
    if (g_clientExoApp->GetParty() != 0) {
        CCParty* party = g_clientExoApp->GetParty();
        value = party->activePartyIds[index];
    }
    int r = g_VirtualMachine->StackPushObject(value);
    return r != 0 ? 0 : -0x27e;
}
