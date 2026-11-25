// Candidate for 0x00401F40 EngineServices::CreateServices.

#include "EngineServices.h"
void* operator new(unsigned int size);


extern EngineServices* g_services;

// FUNCTION: 0x00401F40
bool EngineServices::CreateServices()
{
    g_services = new EngineServices();
    return true;
}
