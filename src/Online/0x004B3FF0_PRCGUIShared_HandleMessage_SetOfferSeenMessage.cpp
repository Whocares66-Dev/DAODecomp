namespace std {
class wstring {
public:
    wchar_t buf[8];
    int pad1;
    unsigned int size;
    int pad2;
    wstring(const wchar_t* s);
    ~wstring();
    wstring& operator=(const wstring& other);
};

template<class T> class vector {
public:
    int pad0;
    T* begin;
    T* end;
    T* cap;
    vector(const void* other);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    void* At(unsigned int index);
    unsigned int GetCount();
};
}

namespace ECBase {
class ECString {
public:
    bool operator==(const std::wstring& other);
};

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

struct SetOfferSeenMessage {
    int pad0;
    unsigned int index;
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
        std::wstring name(L"");
        if (cm != 0) {
            std::vector<void*> arr(((Stub*)&cm->sub)->GetAddress_0xC());
            unsigned int count = arr.begin == 0 ? 0 : (((int)arr.end - (int)arr.begin) >> 2);
            if (count > message.index) {
                ECBase::ECDynArray<void*>* view = (ECBase::ECDynArray<void*>*)&arr;
                ContentItemHost* host = (ContentItemHost*)*(void**)view->At(message.index);
                host->sub.SetFlag(1);
                name = *(std::wstring*)((Stub*)((char*)*(void**)view->At(message.index) + 0xd0))->GetAddress_0xC();
            }
            cm->sub.vf24();
        }
        if (offerMgr != 0 && name.size != 0) {
            ECBase::ECDynArray<ECBase::AddInItem>* arr2 = offerMgr->ReturnThis();
            if (arr2 != 0) {
                unsigned int n = arr2->GetCount();
                unsigned int i = 0;
                if ((int)n > 0) {
                    do {
                        if (((ECBase::AddInItem*)arr2->At(i))->name == name) {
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
