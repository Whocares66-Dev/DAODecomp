#define STDWSTRING_GS_BUFFER
#include <LocString.h>

namespace Messages {
class Message {
public:
    Message();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
bool Send(void* param_1, void* param_2);
}

namespace GUI {
class DialogBoxClosedMessage : public Messages::Message {
public:
    DialogBoxClosedMessage() : Messages::Message() {}
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
};
}


class OnlineFeatures;

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

class CClientExoApp {
public:
    char pad0[0x158];
    void* guiSystem;
};
extern CClientExoApp* g_clientExoApp;

void __fastcall OpenWebPage(OnlineFeatures* features, std::wstring url);

class PRCGUIShared {
public:
    bool HandleMessage_OpenTechnicalHelpMessage(void* message);
};

// FUNCTION: 0x004B2AD0
bool PRCGUIShared::HandleMessage_OpenTechnicalHelpMessage(void* message)
{
    if (g_clientExoApp != 0) {
        if (EclipseGame::Get() != 0) {
            std::wstring url(*LocString(0x6150a).GetText());
            OpenWebPage(EclipseGame::Get()->GetOnlineFeatures(), url);
            void* guiSystem = g_clientExoApp->guiSystem;
            if (guiSystem != 0) {
                GUI::DialogBoxClosedMessage msg;
                Messages::Send(&msg, guiSystem);
            }
        }
    }
    return true;
}
