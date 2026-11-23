#include <winsock2.h>
#include <stdio.h>
#include "CNetLayerSessionListEntry.h"  // verified class header (tools/adopt.py)
// Keep the legacy internal string declarations separate from the VC8 strings.
#define std NetLayerInternalStrings
#include "CNetLayerInternal.h"
#undef std

struct CNetLayerData {
    int pad0[2];
    CNetLayerInternal* internal;
};



// keeps its own CNetLayer: C2065 'CNetLayer_data' : undeclared identifier
class CNetLayer {
public:
    int GetSessionEntryPort(unsigned int index);
private:
    CNetLayerData CNetLayer_data;
    int pad1[(0x43188 - 12) / 4];
    CNetLayerSessionListEntry* sessionEntries;
};

// FUNCTION: 0x00A33EE0
int CNetLayer::GetSessionEntryPort(unsigned int index)
{
    return CNetLayer_data.internal->GetEndpointPort(sessionEntries[index].portEndpointId);
}
