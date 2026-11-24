// AddInItem's legacy dependencies have the same storage layout but distinct declarations.
#define ECBase AddInECBase
#include "Legacy/AddInItemStandIns.h"
#undef ECBase
#define std VerifiedStd
#include "ECBase/ECString.h"
#undef std
extern "C" void _WriteBarrier();
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_WriteBarrier, _ReadWriteBarrier)
namespace ECBase {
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
class String : public AddInECBase::ECString {
public:
    AddInECBase::ECString ToLowerAscii();
};
class OfferManager {
public:
    ECBase::ECDynArray<AddInItem> addIns0;
    void GetAddInUidsForModule(String* moduleName, bool stripSpaces, std::vector<std::wstring>* outNames);
};
// FUNCTION: 0x0049F830
void OfferManager::GetAddInUidsForModule(String* moduleName, bool stripSpaces, std::vector<std::wstring>* outNames)
{
    AddInECBase::ECString lowerModule = moduleName->ToLowerAscii();
    for (unsigned i = 0; i < addIns0.GetCount(); ++i) {
        if (addIns0[i].unk138 == 1 && (ECBase::ECString&)((String&)addIns0.At(i).w54).ToLowerAscii() == (ECBase::ECString&)lowerModule) {
            AddInECBase::ECString uid = ((String&)addIns0.At(i).w38).ToLowerAscii();
            if (stripSpaces) {
                ((ECBase::ECString&)uid).ReplaceAll((ECBase::ECString*)&AddInECBase::ECString(" "), (ECBase::ECString*)&AddInECBase::ECString(""));
            }
            if (uid.size != 0)
                outNames->push_back(uid);
        }
    }
}
