#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include <vector>
// Keep the shared, out-of-line vector size instantiation.
namespace std {
template<> vector<unsigned int>::size_type vector<unsigned int>::size() const;
}
extern "C" void __cdecl _invalid_parameter_noinfo();
struct Stub {
    void* GetAddress_0xC();
};

namespace ECBase {
template <class T>
struct ECDynArray {
    int unk0;
    T* first;
    T* last;
    __forceinline unsigned int Count() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline T& operator[](unsigned int n) {
        if (!(n < Count())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    __forceinline T& Elem(unsigned int i) {
        if (i < Count()) return (*this)[i];
        return s_default;
    }
    static T s_default;
};
}

class CodexEntry {
public:
    int pad0[0x58 / 4];
    Stub resRef;
};

class CodexGroup {
public:
    int pad0[0x9c / 4];
    Stub codexList;
    void* FindEntry(void* resRef);
};

// FUNCTION: 0x006EC7D0
void* CodexGroup::FindEntry(void* resRef)
{
    void* result = 0;
    ECBase::ECDynArray<CodexEntry*>* list = (ECBase::ECDynArray<CodexEntry*>*)codexList.GetAddress_0xC();
    unsigned int i = 0;
    if (((std::vector<unsigned int>*)list)->size() > 0) {
        do {
            if (((ECBase::ECString*)list->Elem(i)->resRef.GetAddress_0xC())->operator==(*(const ECBase::ECString*)resRef)) {
                result = list->Elem(i);
                break;
            }
            ++i;
        } while (i < ((std::vector<unsigned int>*)list)->size());
    }
    return result;
}
