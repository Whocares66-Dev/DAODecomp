
// best attempt, score 20 (0 = match), sol, from a run that did not finish (no-result: rate limited: codex usage limit: {"type":"turn.failed","error":{"message":"Youâ€™ve hit your usage limit. Visit https://ch)
#include "SetAddInSeenMessage.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include <vector>
namespace std {
template<> void vector<unsigned int>::_Tidy();
template<> vector<unsigned int>::vector(const vector<unsigned int>&);
}
// Preserve the game's out-of-line string lifetime and assignment entry points.
class StringOperations {
public:
    void FUN_004C2480(const wchar_t*);
    void FUN_004C0DB0();
    std::wstring& FUN_004C2AB0(const std::wstring&);
};
class LocalString {
public:
    wchar_t storage[sizeof(std::wstring) / sizeof(wchar_t)];
    __forceinline LocalString(const wchar_t* s) { ((StringOperations*)this)->FUN_004C2480(s); }
    __forceinline ~LocalString() { ((StringOperations*)this)->FUN_004C0DB0(); }
    __forceinline void operator=(const std::wstring& s) { ((StringOperations*)this)->FUN_004C2AB0(s); }
};
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
namespace ECBase {
struct AddInRecord {
    char pad0[0x1c];
    ECString name;
    char pad1[0x174 - 0x1c - sizeof(ECString)];
    unsigned char flag174;
    char pad175[0x2a4-0x175];
};

template<class T> class ECDynArray {
public:
    int pad0;
    T* begin;
    T* end;
    T* cap;
    void* At(unsigned int index);
    static T s_default;
    __forceinline unsigned int size() const { return begin == 0 ? 0 : (unsigned int)(((int)end - (int)begin) / (int)sizeof(T)); }
    __forceinline T& operator[](unsigned int i) {
        if (begin == 0 || i >= size()) return s_default;
        T* volatile* p = (T* volatile*)&begin;
        return (*p)[i];
    }
};
}

class Stub {
public:
    void* GetAddress_0xC();
    bool GetByte_0xC();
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
    char pad0[0x88];
    ContentSub sub;
    void MarkStatusDirty();
};

class OnlineFeatures {
public:
    char pad0[0x6d20];
    ContentManager* contentManager;
};

class EclipseGame {
public:
    static EclipseGame* Get();
    ECBase::ECDynArray<ECBase::AddInRecord>* GetAddInManager();
    OnlineFeatures* GetOnlineFeatures();
};

// 0x00401F30 is the alternate entry thunk for EclipseGame::Get.
EclipseGame* FUN_00401F30();

class PRCGUIShared {
public:
    bool HandleMessage_SetAddInSeenMessage(const SetAddInSeenMessage& message);
};

// FUNCTION: 0x004B4190
bool PRCGUIShared::HandleMessage_SetAddInSeenMessage(const SetAddInSeenMessage& message)
{
    const SetAddInSeenMessage* msg = &message;
    if (EclipseGame::Get() != 0) {
        if (FUN_00401F30() != 0) {
            ECBase::ECDynArray<ECBase::AddInRecord>* mgr = EclipseGame::Get()->GetAddInManager();
            OnlineFeatures* online = FUN_00401F30()->GetOnlineFeatures();
            ContentManager* cm = online->contentManager;
            LocalString name(L"");
            if (cm != 0) {
                std::vector<unsigned int> arr(*(const std::vector<unsigned int>*)((Stub*)&cm->sub)->GetAddress_0xC());
                unsigned int count = ((ECBase::ECDynArray<unsigned int>*)&arr)->begin == 0 ? 0 : (((int)((ECBase::ECDynArray<unsigned int>*)&arr)->end - (int)((ECBase::ECDynArray<unsigned int>*)&arr)->begin) >> 2);
                if (count > (unsigned int)message.unk4) {
                    ECBase::ECDynArray<void*>* view = (ECBase::ECDynArray<void*>*)&arr;
                    if (!((Stub*)((char*)*(void**)view->At((unsigned int)message.unk4) + 0x78))->GetByte_0xC()) {
                        cm->MarkStatusDirty();
                    }
                    ((ContentItem*)((char*)*(void**)view->At((unsigned int)message.unk4) + 0x78))->SetFlag(1);
                    name = *(std::wstring*)((Stub*)((char*)*(void**)view->At((unsigned int)message.unk4) + 0xf8))->GetAddress_0xC();
                    cm->sub.vf24();
                }
            }
            int n = mgr->size();
            for (int i = 0; i < n; ++i) {
                if ((*mgr)[i].name == (const ECBase::ECString&)name) {
                    ECBase::AddInRecord* rec;
                    if (mgr->begin == 0 || (unsigned int)i >= mgr->size())
                        rec = &ECBase::ECDynArray<ECBase::AddInRecord>::s_default;
                    else {
                        _ReadWriteBarrier();
                        rec = mgr->begin + i;
                    }
                    rec->flag174 = 1;
                    break;
                }
            }
        }
    }
    return true;
}

