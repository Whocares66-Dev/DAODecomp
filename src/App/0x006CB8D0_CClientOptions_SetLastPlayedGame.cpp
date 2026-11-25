// Candidate for 0x006CB8D0 CClientOptions::SetLastPlayedGame. Check: python tools/daocheck.py <this file>
#include "CClientOptions.h"

extern CClientOptions* g_ClientOptions;

// FUNCTION: 0x006CB8D0
void CClientOptions::SetLastPlayedGame(void* path)
{
    CClientOptions* self = g_ClientOptions;
    if (self != 0) {
        self->attr1A0.Set(*(const ECBase::ECString*)path);
        self->SaveToDragonAgeIni();
        self->CopyToSaved(true);
    }
}
