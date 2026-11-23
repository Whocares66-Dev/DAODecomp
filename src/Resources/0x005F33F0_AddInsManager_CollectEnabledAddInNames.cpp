#include <intrin.h>
#define _interlockedbittestandset windows_bittestandset
#define _interlockedbittestandreset windows_bittestandreset
#include "ECBase/ECString.h"
#include <vector>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
// Preserve the caller's out-of-line string lifetime routines.
class StringTemporary {
    int allocator;
    wchar_t buffer[8];
    unsigned length, capacity;
    void FUN_004C4140(const char* text);
public:
    __forceinline StringTemporary(const char* text, int) { FUN_004C4140(text); }
    __forceinline ~StringTemporary() { ((ECBase::ECString*)this)->~ECString(); }
    __forceinline bool operator==(const StringTemporary& other) {
        return ((ECBase::ECString*)this)->operator==((const ECBase::ECString&)other);
    }
    __forceinline void ReplaceAll(StringTemporary* from, StringTemporary* to) {
        ((ECBase::ECString*)this)->ReplaceAll((ECBase::ECString*)from, (ECBase::ECString*)to);
    }
    __forceinline unsigned size() const { return ((const std::wstring*)this)->size(); }
    __forceinline const std::wstring& text() const { return *(const std::wstring*)this; }
};
class String {
    int pad[7];
public:
    StringTemporary ToLowerAscii();
};
namespace ECBase {
struct AddInRecord {
    String module0;
    String uid;
    int pad38[(0x150-0x38)/4];
    int state150;
    char pad154[9];
    char flag15d;
    char pad15e[0x2a4-0x15e];
};
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    unsigned GetCount();
    static T s_default;
    __forceinline T& FirstAt(unsigned i) {
        if (first) {
            unsigned n = (unsigned)(last-first);
            if (i<n) { _WriteBarrier(); return first[i]; }
        }
        return s_default;
    }
    __forceinline T& operator[](unsigned i) {
        if (first) {
            unsigned n = (unsigned)(last-first);
            if (i<n) { _ReadWriteBarrier(); return first[i]; }
        }
        return s_default;
    }
};
}
class AddInsManager {
public:
    ECBase::ECDynArray<ECBase::AddInRecord> records0;
    void CollectEnabledAddInNames(String* filter_name, unsigned char decorate, std::vector<std::wstring>* out_vector);
};
// FUNCTION: 0x005F33F0
void AddInsManager::CollectEnabledAddInNames(String* filter_name, unsigned char decorate, std::vector<std::wstring>* out_vector)
{
    StringTemporary lower = filter_name->ToLowerAscii();
    for (unsigned i=0; i<records0.GetCount(); ++i) {
        if (records0.FirstAt(i).flag15d && records0[i].state150 == 1 && records0[i].module0.ToLowerAscii() == lower) {
            StringTemporary uid = records0[i].uid.ToLowerAscii();
            if (decorate) {
                uid.ReplaceAll(&StringTemporary(" ",0), &StringTemporary("",0));
            }
            if (uid.size() != 0) out_vector->push_back(uid.text());
        }
    }
}

