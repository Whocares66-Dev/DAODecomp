extern "C" void __cdecl _invalid_parameter_noinfo();
// Candidate for 0x0047F3B0 OnlineFeatures::LoadProfileOfferList. Check: python tools/daocheck.py <this file>

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
private:
    int pad[7];
};
}

namespace ECBase {
class ECString {
public:
    bool operator==(const ECString& other);
    ~ECString();
private:
    char pad[0x1c];
};

}
struct AddInItem {
    char pad0[0x38];
    ECBase::ECString name;
    char pad1[0x1a4 - 0x38 - sizeof(ECBase::ECString)];
    unsigned char flag1a4;
    char pad2[0x1d0 - 0x1a5];
};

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
    ECBase::ECString GetStringById(unsigned int id, const std::wstring& defaultValue);
    unsigned char GetUInt8(unsigned int id, const std::wstring& defaultValue);
};
class File {
public:
    void GetRootRef(void* out);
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
    Gff4::File* file6F10;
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
            ECBase::ECString name = elem.GetStringById(0x65f6, std::wstring());
            if (name == arr->Elem(j)->name) {
                arr->Elem(j)->flag1a4 = elem.GetUInt8(0x65f7, std::wstring()) != 0;
            }
        }
    }
}

