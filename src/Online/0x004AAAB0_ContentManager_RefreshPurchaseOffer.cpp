#include "ECBase/ECString.h"

// Keep automatic string lifetime while avoiding a second GS buffer cookie.
// Storage is opaque; all string operations use the real ECString interface.
struct PurchaseOfferText {
    int storage[sizeof(ECBase::ECString) / sizeof(int)];
    __forceinline PurchaseOfferText(const wchar_t* value) {
        ((ECBase::ECString*)storage)->ECBase::ECString::ECString(value);
    }
    __forceinline ~PurchaseOfferText() {
        ((ECBase::ECString*)storage)->ECBase::ECString::~ECString();
    }
    __forceinline ECBase::ECString& get() { return *(ECBase::ECString*)storage; }
};

// String fields used by this caller; the remaining item data stays opaque.
class AddInItem {
public:
    ECBase::ECString unk0, unk1C, unk38;
    int pad54[(0x118 - 0x54) / 4];
    ECBase::ECString unk118;
    int pad134[(0x1d0 - 0x134) / 4];
};
extern "C" void __cdecl _invalid_parameter_noinfo();
// Candidate for 0x004AAAB0 ContentManager::RefreshPurchaseOffer. Check: python tools/daocheck.py <this file>

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    unsigned int GetCount();
    __forceinline unsigned size() const { return first == 0 ? 0 : last-first; }
    __forceinline T& element(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline T& operator[](unsigned i) { if (i < size()) return element(i); return s_default; }
    T* At(unsigned int index);
    static T s_default;
};
}

namespace SmartData {
class AttrStr {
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
    virtual void unk21(const ECBase::ECString& p);
    ECBase::ECString* GetAddress_0xC();
    char pad[0x24];
};
}

class Stub {
public:
    void* ReturnThis();
};

class OnlineFeatures {
public:
    char pad0[0x6d1c];
    Stub* offerMgr;
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

class ContentManager {
public:
    char pad0[0xdc];
    SmartData::AttrStr field_0xDC;
    SmartData::AttrStr field_0x104;
    SmartData::AttrStr field_0x12C;
    SmartData::AttrStr field_0x154;
    void RefreshPurchaseOffer();
};

#pragma inline_depth(0)
// FUNCTION: 0x004AAAB0
void ContentManager::RefreshPurchaseOffer()
{
    if (EclipseGame::Get() != 0) {
        OnlineFeatures* f = EclipseGame::Get()->GetOnlineFeatures();
        Stub* mgr = f->offerMgr;
        if (mgr != 0) {
            ECBase::ECDynArray<AddInItem>* arr = (ECBase::ECDynArray<AddInItem>*)mgr->ReturnThis();
            if (arr != 0) {
                unsigned int index = 0;
                if (arr->GetCount() > 0) {
                    ECBase::ECString* key = field_0xDC.GetAddress_0xC();
                    
                    do {
                        if (!(*arr)[index].unk38.operator==(*key)) {
                            ++index;
                            continue;
                        } else {
                            field_0x104.unk21(arr->At(index)->unk0);
                            field_0x12C.unk21(arr->At(index)->unk118);
                            field_0x154.unk21(arr->At(index)->unk1C);
                            return;
                        }

                        
                    } while (index < arr->GetCount());
                }
            }
        }
    }
    { PurchaseOfferText text(L""); field_0xDC.unk21(text.get()); }
    { PurchaseOfferText text(L""); field_0x104.unk21(text.get()); }
    { PurchaseOfferText text(L""); field_0x12C.unk21(text.get()); }
    { PurchaseOfferText text(L""); field_0x154.unk21(text.get()); }
}

