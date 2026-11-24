// Preserve the ABI names of the AddInItem string and the specialized basic_string.
#define pair AddInPair
#define vector AddInVector
#define ECString AddInString
#include "Legacy/AddInItemStandIns.h"
#undef ECString
#undef vector
#undef pair

#define wstring BasicWideString
#include "ECBase/ECString.h"
#undef wstring
// Candidate for 0x0047F3B0 OnlineFeatures::LoadProfileOfferList. Check: python tools/daocheck.py <this file>

namespace ECBase {
template<class T> class ECDynArray {
public:
    unsigned int GetCount();
    T* Elem(unsigned int j) {
        unsigned int n = first ? (unsigned int)(((char*)last - (char*)first) / 0x1d0) : 0;
        if (j < n) {
            if (!(j < (first ? (unsigned)(last - first) : 0))) _invalid_parameter_noinfo();
            return &first[j];
        }
        return &s_default;
    }
    static T s_default;
private:
    int unk0;
    T* first;
    T* last;
};
}

namespace Gff4 {
class BlockRef {
public:
    void* a;
    int b;
    int c;
    void GetStructListField(void* out, unsigned int id);
    unsigned int GetListCount();
    void GetStructListElement(void* out, unsigned int index);
    ECBase::ECString* GetStringById(void* result, unsigned int id, const std::wstring& defaultValue);
    unsigned char GetUInt8(unsigned int id, const std::wstring& defaultValue);
};
// RootedFile (Gff4/RootedFile.h) cannot sit beside this unit's ECDynArray and AddInItem renames yet
class RootedFile {
public:
    void GetRootRef(void* out);  // 0x004DAAA0
};
}

class OfferManager {
public:
    ECBase::ECDynArray<AddInItem>* GetOfferList();
};

class LockerManager;
class ContentManager;
class HttpManager;

class OnlineFeatures {
public:
    void LoadProfileOfferList();
private:
    char pad0[0x6D1C];
    OfferManager* offerMgr;
    char pad1[0x6F10 - 0x6D20];
    Gff4::RootedFile* file6F10;
};

class OfferName {
    __declspec(align(4)) char storage[sizeof(ECBase::ECString)];
public:
    __forceinline OfferName(Gff4::BlockRef& elem, const std::wstring& fallback) {
        elem.GetStringById(storage, 0x65f6, fallback);
    }
    ECBase::ECString& value() { return *reinterpret_cast<ECBase::ECString*>(storage); }
    ~OfferName() { value().~ECString(); }
};

// FUNCTION: 0x0047F3B0
void OnlineFeatures::LoadProfileOfferList()
{
    if (file6F10 == 0) {
        return;
    }
    Gff4::BlockRef root;
    file6F10->GetRootRef(&root);
    if (offerMgr == 0) {
        return;
    }
    ECBase::ECDynArray<AddInItem>* arr = offerMgr->GetOfferList();
    Gff4::BlockRef list;
    root.GetStructListField(&list, 0x65f5);
    if (arr == 0 || list.a == 0) {
        return;
    }
    int count = arr->GetCount();
    int listCount = list.GetListCount();
    for (int k = 0; k < listCount; ++k) {
        for (int j = 0; j < count; ++j) {
            Gff4::BlockRef elem;
            list.GetStructListElement(&elem, k);
            OfferName name(elem, std::wstring());
            if (name.value() == reinterpret_cast<const ECBase::ECString&>(arr->Elem(j)->w38)) {
                arr->Elem(j)->unk1a4 = elem.GetUInt8(0x65f7, std::wstring()) != 0;
            }
        }
    }
}

