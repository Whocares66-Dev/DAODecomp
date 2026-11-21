void __cdecl _invalid_parameter_noinfo();
#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class Stub {
public:
    void* GetAddress_0xC();
};

namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& operator[](unsigned int i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    T& operator[](unsigned int i) {
        if (i < this->size()) return std::vector<T>::operator[](i);
        return s_default;
    }
};
}

class CCItem {
public:
    int pad0[0x4bc / 4];
    Stub runeSlots;
    void SetMaterialType(int type);
};

class CClientExoApp {
public:
    CCItem* GetItemById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETITEMMATERIALTYPE(int, int);
};

__forceinline bool ContainsRune(ECBase::ECDynArray<unsigned int>* a, unsigned int count, unsigned int i)
{
    for (; i < count; ++i) {
        if ((*a)[i] != 0xffffffff) return true;
    }
    return false;
}

// FUNCTION: 0x00669F90
int ScriptCommand::SETITEMMATERIALTYPE(int, int)
{
    unsigned int i = 0;
    int obj = -1;
    int mat = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&mat) == 0)
        return -639;
    CCItem* item = g_clientExoApp->GetItemById(obj);
    if (item == 0)
        return 0;
    ECBase::ECDynArray<unsigned int>* a = (ECBase::ECDynArray<unsigned int>*)item->runeSlots.GetAddress_0xC();
    if (ContainsRune(a, a->size(), i)) return 0;
    item->SetMaterialType(mat);
    return 0;
}

