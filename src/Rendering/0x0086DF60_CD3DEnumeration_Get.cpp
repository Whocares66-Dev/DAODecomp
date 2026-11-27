#include <vector>
#include "CD3DEnumeration.h"



// FUNCTION: 0x0086DF60
CD3DEnumeration* CD3DEnumeration::Get()
{
    static CD3DEnumeration s_instance;
    return &s_instance;
}
