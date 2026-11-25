#include "Eclipse/GroupedInputMappings.h"


extern Eclipse::GroupedInputMappings* g_groupedInputMappings;

// FUNCTION: 0x00895DC0
Eclipse::GroupedInputMappings* Eclipse::GroupedInputMappings::Get()
{
    if (g_groupedInputMappings == 0) {
        g_groupedInputMappings = new GroupedInputMappings();
    }
    return g_groupedInputMappings;
}
