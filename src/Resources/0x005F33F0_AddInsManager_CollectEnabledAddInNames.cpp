#include <intrin.h>
namespace ECBase {
class ECString {
public:
    bool operator==(const ECString&);
    void ReplaceAll(ECString* from, ECString* to);
};
}
namespace std {
class wstring : public ECBase::ECString {
public:
    wchar_t* ptr;
    wchar_t buf[8];
    unsigned len, cap;
    wstring(const char* text);
    __forceinline wstring(const char* text, int) { this->std::wstring::wstring(text); }
    ~wstring();
};
template<class T> class vector {
public:
    void push_back(const T& value);
};
}
class String {
    int pad[7];
public:
    std::wstring ToLowerAscii();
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
    std::wstring lower = filter_name->ToLowerAscii();
    for (unsigned i=0; i<records0.GetCount(); ++i) {
        if (records0.FirstAt(i).flag15d && records0[i].state150 == 1 && records0[i].module0.ToLowerAscii() == lower) {
            std::wstring uid = records0[i].uid.ToLowerAscii();
            if (decorate) {
                uid.ReplaceAll(&std::wstring(" ",0), &std::wstring("",0));
            }
            if (uid.len != 0) out_vector->push_back(uid);
        }
    }
}

