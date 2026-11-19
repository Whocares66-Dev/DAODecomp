// Candidate for 0x00A33E50 CNetLayer::ParseAddressString. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CNetLayerInternal {
public:
    int ParseAddressString(char* text, int* outKind, unsigned int* outAddress, void* unused, unsigned int* outPort);
};

class CNetLayer {
public:
    char pad0[8];
    CNetLayerInternal* internal;
    int ParseAddressString(char* text, int* outKind, unsigned int* outAddress, void* arg4, unsigned int* outPort);
};

// FUNCTION: 0x00A33E50
int CNetLayer::ParseAddressString(char* text, int* outKind, unsigned int* outAddress, void* arg4, unsigned int* outPort)
{
    return internal->ParseAddressString(text, outKind, outAddress, arg4, outPort);
}
