#include "PlotGroup.h"

extern unsigned short g_plotGroupLastId;

// FUNCTION: 0x006EB5C0
void PlotGroup::AssignIdIfUnset()
{
    if (priority.Get() == 0xffff) {
        g_plotGroupLastId = g_plotGroupLastId + 1;
        priority.Set(g_plotGroupLastId);
    }
}
