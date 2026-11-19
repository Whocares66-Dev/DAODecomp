// Candidate for 0x00721B10 GUI::GUIScreenshots::ClearLists.

class Stub {
public:
    void* GetAddress_0xC();
};

namespace ECBase {
class ECString;
template<class T>
class ECDynArray {
public:
    void Clear(bool freeStorage);
};
}

namespace SmartData {
class NoMemberLookup;
class InternalStorage;
class ObserverNotification;
template<class A, class B, class C, class D>
class Attribute;
}

class ArrHolder {
public:
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void Release();   // slot 9 (+0x24)
    int pad[6];
};

namespace GUI {
class GUIScreenshots {
public:
    char pad0[0xC0];
    ArrHolder listA;          // 0xC0
    ArrHolder listB;          // 0xDC
    ArrHolder listC;          // 0xF8
    ArrHolder listD;          // 0x114
    ArrHolder listE;          // 0x130
    void ClearLists();
};
}

// FUNCTION: 0x00721B10
void GUI::GUIScreenshots::ClearLists()
{
    ((ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >*)((Stub*)&listA)->GetAddress_0xC())->Clear(false);
    listA.Release();

    ((ECBase::ECDynArray<int>*)((Stub*)&listD)->GetAddress_0xC())->Clear(false);
    listD.Release();

    ((ECBase::ECDynArray<int>*)((Stub*)&listC)->GetAddress_0xC())->Clear(false);
    listC.Release();

    ((ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >*)((Stub*)&listB)->GetAddress_0xC())->Clear(false);
    listB.Release();

    ((ECBase::ECDynArray<int>*)((Stub*)&listE)->GetAddress_0xC())->Clear(false);
    listE.Release();
}
