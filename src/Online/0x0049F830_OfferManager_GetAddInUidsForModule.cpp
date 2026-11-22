#include <intrin.h>
namespace std {
class wstring {
public:
    int unk0;
    wchar_t data[8];
    unsigned size;
    unsigned capacity;
    wstring(const char* text);
    ~wstring();
};
template<class T> class vector {
public:
    void push_back(const T& value);
};
}
namespace ECBase {
class ECString : public std::wstring {
public:
    ECString(const char* text) : std::wstring(text) {}
    bool operator==(const ECString& other);
    void ReplaceAll(ECString* from, ECString* to);
};
template<class T> class ECDynArray {
public:
    int unk0;
    int first;
    int last;
    int unkC;
    unsigned GetCount();
    static T s_default;
    T& operator[](unsigned i) { int p = first; if (p && i < (unsigned)((last-p) / (int)sizeof(T))) { _WriteBarrier(); return *(T*)(p + i * sizeof(T)); } return s_default; }
    __forceinline T& At(unsigned i) { unsigned count = first ? (last-first) / (int)sizeof(T) : 0; if (i < count) { _ReadWriteBarrier(); return *(T*)(first + i * sizeof(T)); } return s_default; }
};
}
class String : public ECBase::ECString {
public:
    ECBase::ECString ToLowerAscii();
};
struct AddInItem {
    char pad0[0x38];
    String name38;
    String name54;
    char pad1[0x138 - 0x54 - 0x1c];
    int flag138;
    char pad2[0x1d0 - 0x13c];
};
class OfferManager {
public:
    ECBase::ECDynArray<AddInItem> addIns0;
    void GetAddInUidsForModule(String* moduleName, bool stripSpaces, std::vector<std::wstring>* outNames);
};
// FUNCTION: 0x0049F830
void OfferManager::GetAddInUidsForModule(String* moduleName, bool stripSpaces, std::vector<std::wstring>* outNames)
{
    ECBase::ECString lowerModule = moduleName->ToLowerAscii();
    for (unsigned i = 0; i < addIns0.GetCount(); ++i) {
        if (addIns0[i].flag138 == 1 && addIns0.At(i).name54.ToLowerAscii() == lowerModule) {
            ECBase::ECString uid = addIns0.At(i).name38.ToLowerAscii();
            if (stripSpaces) {
                uid.ReplaceAll(&ECBase::ECString(" "), &ECBase::ECString(""));
            }
            if (uid.size != 0)
                outNames->push_back(uid);
        }
    }
}
