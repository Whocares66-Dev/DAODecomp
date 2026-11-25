// Candidate for 0x004BFFD0 EngineServices::GetLog.

#include "EngineServices.h"
class EngineServices;
#include "Stub.h"

extern EngineServices* g_services;



// FUNCTION: 0x004BFFD0
void* EngineServices::GetLog()
{
    if (g_services != 0) {
        return ((Stub*)g_services)->GetDword_0x4();
    }
    return 0;
}
