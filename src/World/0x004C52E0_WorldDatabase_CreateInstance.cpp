#include "WorldDatabase.h"
namespace Stub {
void NoOp();
}


extern WorldDatabase* g_worldDatabase;

// FUNCTION: 0x004C52E0
void* WorldDatabase::CreateInstance()
{
    Stub::NoOp();
    return g_worldDatabase = new WorldDatabase();
}
