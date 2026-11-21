#include <windows.h>
namespace std {
class wstring {
public:
    char pad[0x1c];
    wstring();
    ~wstring();
    unsigned find(wchar_t, unsigned) const;
    const wchar_t* c_str() const { return *(unsigned*)((char*)this+0x18) >= 8 ? *(const wchar_t**)((char*)this+4) : (const wchar_t*)((char*)this+4); }
};
}
namespace ECBase {
class ECString : public std::wstring {
public:
    std::wstring Left(unsigned n);
    static void __cdecl Format(void*, const wchar_t*, ...);
};
}
namespace ECMemory { void __cdecl operator_delete(void*); }
class CutscenePlayer { public: ~CutscenePlayer(); };
class CCObject { public: void ResumeEffects(); };
class CClientExoApp { public: CCObject* GetCreatureById(unsigned); };
extern CClientExoApp* g_clientExoApp;
class OnlineFeatures { public: void SendOnlineTelemetry(unsigned, unsigned, std::wstring*, int); };
class EclipseGame { public: static EclipseGame* Get(); OnlineFeatures* GetOnlineFeatures(); };
class Conversation { public: ECBase::ECString GetString_0x0(); };
class GameModeDialog {
public:
    int pad0[0x170 / 4]; int ownerId; int pad1[(0x1c8 - 0x174) / 4];
    Conversation* conversation; int pad2[(0x208 - 0x1cc) / 4];
    CutscenePlayer* lineCutscene; int pad3[(0x30c - 0x20c) / 4];
    unsigned skippedCount, watchedCount;
    void AbortConversation(); void ResetConversationState(); void MarkFinished();
};
// FUNCTION: 0x0068F470
void GameModeDialog::AbortConversation() {
    if (lineCutscene) { CutscenePlayer* cs = lineCutscene; cs->~CutscenePlayer(); ECMemory::operator_delete(cs); lineCutscene = 0; }
    CCObject* obj = g_clientExoApp->GetCreatureById(ownerId);
    if (obj) obj->ResumeEffects();
    if (conversation) {
        std::wstring result;
        ECBase::ECString::Format(&result, L"%ls_S%u_W%u", conversation->GetString_0x0().Left(conversation->GetString_0x0().find(L'.', 0)).c_str(), skippedCount, watchedCount);
        EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x44534b50, &result, 0);
    }
    ResetConversationState();
    if (lineCutscene) { CutscenePlayer* cs = lineCutscene; cs->~CutscenePlayer(); ECMemory::operator_delete(cs); lineCutscene = 0; }
    MarkFinished();
}

