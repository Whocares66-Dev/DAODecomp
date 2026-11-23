#include "SetOfferSeenMessage.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include <vector>
#pragma strict_gs_check(on)

struct OfferNameTraits : std::char_traits<wchar_t> {};
typedef std::basic_string<wchar_t, OfferNameTraits> OfferName;
namespace std {
template<> basic_string<wchar_t, OfferNameTraits>::basic_string(const wchar_t*);
template<> basic_string<wchar_t, OfferNameTraits>::~basic_string();
template<> OfferName& basic_string<wchar_t, OfferNameTraits>::operator=(const OfferName&);
template<> void vector<void*>::_Tidy();
}

namespace ECBase {
struct AddInItem {
    char pad0[0x38];
    ECString name;
    char pad1[0x1a4 - 0x38 - sizeof(ECString)];
    unsigned char flag1a4;
};

template<class T> class ECDynArray {
public:
    int pad0;
    T* begin;
    T* end;
    T* cap;
    void* At(unsigned int index);
    unsigned int GetCount();
};
}

class Stub {
public:
    void* GetAddress_0xC();
    ECBase::ECDynArray<ECBase::AddInItem>* ReturnThis();
};

class ContentItem {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void SetFlag(int v);
};

class ContentSub {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void vf24();
};

class ContentManager {
public:
    char pad0[0xc0];
    ContentSub sub;
};

class ContentItemHost {
public:
    char pad0[0x78];
    ContentItem sub;
};

class OnlineFeatures {
public:
    char pad0[0x6d1c];
    Stub* offerMgr;
    ContentManager* contentManager;
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

class PRCGUIShared {
public:
    bool HandleMessage_SetOfferSeenMessage(const SetOfferSeenMessage& message);
};

// FUNCTION: 0x004B3FF0
bool PRCGUIShared::HandleMessage_SetOfferSeenMessage(const SetOfferSeenMessage& message)
{
    if (EclipseGame::Get() != 0) {
        Stub* offerMgr = EclipseGame::Get()->GetOnlineFeatures()->offerMgr;
        ContentManager* cm = EclipseGame::Get()->GetOnlineFeatures()->contentManager;
        OfferName name(L"");
        if (cm != 0) {
            std::vector<void*> arr(*(std::vector<void*>*)((Stub*)&cm->sub)->GetAddress_0xC());
            ECBase::ECDynArray<void*>* raw = (ECBase::ECDynArray<void*>*)&arr;
            unsigned int count = raw->begin == 0 ? 0 : (((int)raw->end - (int)raw->begin) >> 2);
            if (count > (unsigned int)message.field4) {
                ECBase::ECDynArray<void*>* view = (ECBase::ECDynArray<void*>*)&arr;
                ContentItemHost* host = (ContentItemHost*)*(void**)view->At((unsigned int)message.field4);
                host->sub.SetFlag(1);
                name = *(OfferName*)((Stub*)((char*)*(void**)view->At((unsigned int)message.field4) + 0xd0))->GetAddress_0xC();
            }
            cm->sub.vf24();
        }
        if (offerMgr != 0 && ((const ECBase::ECString*)&name)->size() != 0) {
            ECBase::ECDynArray<ECBase::AddInItem>* arr2 = offerMgr->ReturnThis();
            if (arr2 != 0) {
                unsigned int n = arr2->GetCount();
                unsigned int i = 0;
                if ((int)n > 0) {
                    do {
                        if (((ECBase::AddInItem*)arr2->At(i))->name == *(const ECBase::ECString*)&name) {
                            ((ECBase::AddInItem*)arr2->At(i))->flag1a4 = 1;
                            break;
                        }
                        i = i + 1;
                    } while ((int)i < (int)n);
                }
            }
        }
    }
    return true;
}
