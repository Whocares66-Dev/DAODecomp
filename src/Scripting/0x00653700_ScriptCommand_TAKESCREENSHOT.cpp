#include <windows.h>
#define STDWSTRING_GS_BUFFER
#include <LocString.h>

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPopString(std::wstring* value);
};

extern CVirtualMachine* g_pVirtualMachine;

namespace Messages {
class Message {
public:
    Message();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read(void* stream);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
};
}

class TakeScreenshotMessage : public Messages::Message {
public:
    TakeScreenshotMessage();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~TakeScreenshotMessage();
    virtual void Read(void* stream);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    bool flag4;
    std::wstring name8;
    std::wstring name24;
    std::wstring name40;
    std::wstring name5c;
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
    std::wstring name;
    std::wstring text;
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
        text = *(std::wstring*)LocString(0x615f3).GetText();
        break;
    case 1:
        text = *(std::wstring*)LocString(0x615f2).GetText();
        break;
    case 2:
        text = *(std::wstring*)LocString(0x61bbc).GetText();
        if (text.size == 0)
            text = *(std::wstring*)LocString(0x615f3).GetText();
        break;
    case 3:
        text = *(std::wstring*)LocString(0x61bbb).GetText();
        if (text.size == 0)
            text = *(std::wstring*)LocString(0x615f2).GetText();
        break;
    }
    bool bad = !LocString(id1).EnsureResolved() || !LocString(id2).EnsureResolved();
    if (!bad) {
        TakeScreenshotMessage msg;
        msg.flag4 = mode != 0;
        msg.name8 = *(std::wstring*)LocString(id1).GetText();
        msg.name24 = *(std::wstring*)LocString(id2).GetText();
        msg.name40 = text;
        msg.name5c = name;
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
