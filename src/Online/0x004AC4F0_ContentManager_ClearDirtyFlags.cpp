// Candidate for 0x004AC4F0 ContentManager::ClearDirtyFlags. Check: python tools/daocheck.py <this file>

namespace std {
template<class T> class vector {
public:
    void* proxy;
    T* first;
    T* last;
    T* end;
    vector(const vector& other);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

class PRCOffer;
class PRCDownloadingContent;
class PRCInstalledContent;
namespace ECBase {
template<class T> class ECDynArray { public: static T s_default; };
}
namespace SmartData {
class NoMemberLookup;
class IndexedPointerMemberLookup;
class InternalStorage;
class ObserverNotification;
template<class T, class L, class S, class N> class Attribute {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6();
    virtual void unk7();
    virtual void unk8();
    virtual void unk9();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk20();
    virtual void unk21(int value);
    void* GetAddress_0xC();
    int pad[6];
};
}
typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrInt;
class PRCContent { public: char pad0[0x68]; AttrInt field_0x68; };
class PRCOffer : public PRCContent {};
class PRCDownloadingContent : public PRCContent {};
class PRCInstalledContent : public PRCContent {};
typedef SmartData::Attribute<ECBase::ECDynArray<PRCOffer*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrOffer;
typedef SmartData::Attribute<ECBase::ECDynArray<PRCDownloadingContent*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrDownloading;
typedef SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrInstalled;
class ContentManager {
public:
    char pad0[0x88];
    AttrInstalled field_0x88;
    AttrDownloading field_0xA4;
    AttrOffer field_0xC0;
    void ClearDirtyFlags();
};

template<class T> __forceinline int ArraySize(const std::vector<T>& v) { return v.first == 0 ? 0 : ((int)v.last-(int)v.first)>>2; }

// FUNCTION: 0x004AC4F0
void ContentManager::ClearDirtyFlags()
{
    std::vector<unsigned int> v1(*(std::vector<unsigned int>*)field_0xC0.GetAddress_0xC());
    int count = (v1.first == 0) ? 0 : ((int)v1.last - (int)v1.first) >> 2;
    for (int i = 0; i < count; ++i) {
        void** pp;
        if (v1.first == 0 || (unsigned)i >= (unsigned)(((int)v1.last - (int)v1.first) >> 2))
            pp = (void**)&ECBase::ECDynArray<PRCOffer*>::s_default;
        else
            pp = (void**)v1.first + i;
        PRCContent* o = (PRCContent*)*pp;
        o->field_0x68.unk21(0);
    }
    field_0xC0.unk9();

    std::vector<unsigned int> v2(*(std::vector<unsigned int>*)field_0xA4.GetAddress_0xC());
    count = ArraySize(v2);
    for (int i = 0; i < count; ++i) {
        void** pp;
        if (v2.first == 0 || (unsigned)i >= (unsigned)ArraySize(v2))
            pp = (void**)&ECBase::ECDynArray<PRCDownloadingContent*>::s_default;
        else
            pp = (void**)v2.first + i;
        PRCContent* o = (PRCContent*)*pp;
        o->field_0x68.unk21(0);
    }
    field_0xA4.unk9();

    std::vector<unsigned int> v3(*(std::vector<unsigned int>*)field_0x88.GetAddress_0xC());
    count = (v3.first == 0) ? 0 : ((int)v3.last - (int)v3.first) >> 2;
    for (int i = 0; i < count; ++i) {
        void** pp;
        if (v3.first == 0 || (unsigned)i >= (unsigned)(((int)v3.last - (int)v3.first) >> 2))
            pp = (void**)&ECBase::ECDynArray<PRCInstalledContent*>::s_default;
        else
            pp = (void**)v3.first + i;
        PRCContent* o = (PRCContent*)*pp;
        o->field_0x68.unk21(0);
    }
    field_0x88.unk9();
}

