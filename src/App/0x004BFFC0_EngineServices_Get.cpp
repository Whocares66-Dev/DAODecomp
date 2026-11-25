#include "EngineServices.h"
extern int g_services;
// FUNCTION: 0x004BFFC0
void* EngineServices::Get()
{
    return (void*)(g_services);
}
