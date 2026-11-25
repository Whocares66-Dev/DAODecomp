// Candidate for 0x005DD600 CClientOptions::DestroyGlobals. Check: python tools/daocheck.py <this file>

#include "CClientOptions.h"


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
