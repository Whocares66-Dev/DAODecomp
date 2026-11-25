#include "WorldDatabase.h"
extern int g_worldDatabase;
// FUNCTION: 0x004C5380
WorldDatabase* WorldDatabase::Get()
{
    return (WorldDatabase*)(g_worldDatabase);
}
