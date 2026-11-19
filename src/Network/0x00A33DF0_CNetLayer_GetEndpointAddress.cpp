// Candidate for 0x00A33DF0 CNetLayer::GetEndpointAddress. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CNetLayerInternal {
public:
    int GetEndpointAddress(unsigned int endpointId, int* outKind, void** outAddress, void* unused, unsigned int* outPort);
};

class CNetLayer {
public:
    int pad0[2];
    CNetLayerInternal* internal;

    int GetEndpointAddress(int endpointId, int* outKind, unsigned int** outAddress, int unused, unsigned int* outPort);
};

// FUNCTION: 0x00A33DF0
int CNetLayer::GetEndpointAddress(int endpointId, int* outKind, unsigned int** outAddress, int unused, unsigned int* outPort)
{
    return internal->GetEndpointAddress(endpointId, outKind, (void**)outAddress, (void*)unused, outPort);
}
