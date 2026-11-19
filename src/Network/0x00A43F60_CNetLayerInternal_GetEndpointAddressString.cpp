#define WIN32_LEAN_AND_MEAN
#include <windows.h>

struct in_addr { union { struct { unsigned char s_b1, s_b2, s_b3, s_b4; } S_un_b; struct { unsigned short s_w1, s_w2; } S_un_w; unsigned long S_addr; } S_un; };
extern "C" __declspec(dllimport) char* __stdcall inet_ntoa(struct in_addr in);

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const char* s);
    ~wstring();
};
}

extern std::wstring g_emptyString;
extern unsigned char DAT_00B58DF0;
extern unsigned char DAT_00B58DF1;

class CNetLayerInternal {
public:
    char pad0[0x30];
    unsigned int endpointCapacity;
    unsigned char* endpointKinds;
    char pad1[4];
    void* endpointRecords;
    void* GetEndpointAddressString(unsigned int endpointId);
};

// FUNCTION: 0x00A43F60
void* CNetLayerInternal::GetEndpointAddressString(unsigned int endpointId)
{
    if (endpointId < endpointCapacity && endpointKinds[endpointId] != DAT_00B58DF0 &&
        endpointKinds[endpointId] == DAT_00B58DF1) {
        static std::wstring s_text(inet_ntoa(*(struct in_addr*)((char*)endpointRecords + endpointId * 0x10 + 4)));
        return &s_text;
    }
    return &g_emptyString;
}
