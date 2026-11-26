#include "CClientOptions.h"
#include "Input.h"
#include "Graphics/GraphicsDriver.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)

class ClientOptionsBlock {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual ~ClientOptionsBlock();
};

extern CClientOptions* g_ClientOptions;
extern ClientOptionsBlock* g_ClientOptionsSaved;
extern ClientOptionsBlock* g_ClientOptionsDefaults;

// From src/App/0x005DD600_CClientOptions_DestroyGlobals.cpp
// FUNCTION: 0x005DD600
void __cdecl CClientOptions::DestroyGlobals(void)
{
    if (g_ClientOptions != 0) {
        delete g_ClientOptions;
        g_ClientOptions = 0;
    }
    if (g_ClientOptionsSaved != 0) {
        delete g_ClientOptionsSaved;
        g_ClientOptionsSaved = 0;
    }
    if (g_ClientOptionsDefaults != 0) {
        delete g_ClientOptionsDefaults;
        g_ClientOptionsDefaults = 0;
    }
}

// From src/App/0x005DD750_CClientOptions_StaticClassInfo.cpp
// FUNCTION: 0x005DD750
DAO_IMPLEMENT_CLASS_INFO(CClientOptions, SmartData::SmartObject::StaticClassInfo())

// From src/App/0x005E3B80_CClientOptions_OnNotify.cpp
// FUNCTION: 0x005E3B80
void Messages::MessageObserver::OnNotify(void* observable)
{
    if (observable == ((char*)this + 8) + 0x488) {
        if (D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver() != 0) {
            D3DDriver::D3DGraphicsDriverManager* m = D3DDriver::D3DGraphicsDriverManager::Get();
            m->GetCurrentDriver()->ApplyBrightnessContrastGamma(0.0f, 0.0f, ((CClientOptions*)(((char*)this + 8) - 8))->GetGamma());
            return;
        }
    }
    else {
        if (observable == ((char*)this + 8) + 0x8b8) {
            ((CClientOptions*)(((char*)this + 8) - 8))->BuildRefreshRateChoices();
            return;
        }
        if (observable == ((char*)this + 8) + 0x348) {
            Input::SetPerformActionKeys();
        }
    }
}
