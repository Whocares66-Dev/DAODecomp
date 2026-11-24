#include <windows.h>
// Keep the message header's minimal string layout separate from LocString's string interface.
#define wstring ScreenshotHeaderWString
#include "TakeScreenshotMessage.h"
#undef wstring
#include <LocString.h>

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPopString(ECBase::ECString* value);
};

extern CVirtualMachine* g_pVirtualMachine;

// The original local's string buffers participate in VC8 /GS stack ordering.
// Use aligned character storage to retain that property with the minimal header strings.
#include <new>
struct ScreenshotMessageStorage;
__forceinline void* operator new(size_t, ScreenshotMessageStorage* p) { return p; }
struct ScreenshotMessageStorage {
    __declspec(align(4)) wchar_t buffer[sizeof(TakeScreenshotMessage) / sizeof(wchar_t)];
    __forceinline ScreenshotMessageStorage() { new (this) TakeScreenshotMessage; }
    __forceinline ~ScreenshotMessageStorage() { get().TakeScreenshotMessage::~TakeScreenshotMessage(); }
    __forceinline TakeScreenshotMessage& get() { return *(TakeScreenshotMessage*)buffer; }
};

class GameModeController {
public:
    void HandleMessage_TakeScreenshotMessage(TakeScreenshotMessage* msg);
};

class Notifications {
public:
    void AddScreenshotAlert(unsigned int a, unsigned int b, unsigned int c);
};

class CCParty {
public:
    char pad0[0x330];
    Notifications notifications;
};

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameMode;
    CCParty* GetParty();
};

struct ByteOption {
    unsigned char GetByte_0xC();
};

struct CClientOptions {
    char pad0[0x2b0];
    ByteOption opt2b0;
    char pad1[0x50 - 1];
    ByteOption opt300;
};

extern CClientExoApp* g_clientExoApp;
extern CClientOptions* g_ClientOptions;
extern int g_emptyString;

class ScriptCommand {
public:
    int TAKESCREENSHOT(int, int argc);
};

// FUNCTION: 0x00653700
int ScriptCommand::TAKESCREENSHOT(int, int argc)
{
    int mode = 0;
    unsigned id1 = 0;
    unsigned id2 = 0;
    unsigned id3 = 0;
    ECBase::ECString name;
    ECBase::ECString text;
    if (argc > 0) {
        if (g_pVirtualMachine->StackPopInteger(&mode) == 0)
            return -639;
        if (!(g_pVirtualMachine->StackPopInteger((int*)&id1) &&
              g_pVirtualMachine->StackPopInteger((int*)&id2) &&
              g_pVirtualMachine->StackPopInteger((int*)&id3) &&
              g_pVirtualMachine->StackPopString(&name)))
            return -639;
    }
    if (g_ClientOptions->opt2b0.GetByte_0xC() == 0)
        return 0;
    switch (id3) {
    case 0:
        text = *(ECBase::ECString*)LocString(0x615f3).GetText();
        break;
    case 1:
        text = *(ECBase::ECString*)LocString(0x615f2).GetText();
        break;
    case 2:
        text = *(ECBase::ECString*)LocString(0x61bbc).GetText();
        if (text.size() == 0)
            text = *(ECBase::ECString*)LocString(0x615f3).GetText();
        break;
    case 3:
        text = *(ECBase::ECString*)LocString(0x61bbb).GetText();
        if (text.size() == 0)
            text = *(ECBase::ECString*)LocString(0x615f2).GetText();
        break;
    }
    bool bad = !LocString(id1).EnsureResolved() || !LocString(id2).EnsureResolved();
    if (!bad) {
        ScreenshotMessageStorage storage;
        TakeScreenshotMessage& msg = storage.get();
        msg.flag4 = mode != 0;
        ((ECBase::ECString&)msg.name8) = *(ECBase::ECString*)LocString(id1).GetText();
        ((ECBase::ECString&)msg.name24) = *(ECBase::ECString*)LocString(id2).GetText();
        ((ECBase::ECString&)msg.name40) = text;
        ((ECBase::ECString&)msg.name5c) = name;
        GameModeController* gm = g_clientExoApp->gameMode;
        gm->HandleMessage_TakeScreenshotMessage(&msg);
        if (g_ClientOptions->opt300.GetByte_0xC() && g_clientExoApp->GetParty() != 0) {
            LocString* alert;
            CCParty* party;
            (alert = &LocString(0x60afc), party = g_clientExoApp->GetParty(),
             party->notifications.AddScreenshotAlert(
                (unsigned)alert->GetText(), (unsigned)&g_emptyString, 0));
        }
    }
    return 0;
}
