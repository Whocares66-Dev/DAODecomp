#include <winsock2.h>
#include <string.h>

int FID_conflict__sscanf(const char* text, const char* fmt, ...);
char* strtok(char* str, const char* delim);

class CNetLayerInternal {
public:
    char pad0[0x24];
    unsigned int udpPort;
    unsigned int udpSecondPort;
    char pad1[0x30 - 0x28 - 4];
    unsigned int endpointCapacity;
    void* endpointRecords;
    unsigned int* endpointPins;
    int localAddressesFilled;
    int localAddressCount;
    int ParseAddressString(char* text, int* outKind, unsigned int* outAddress, void* unused, unsigned int* outPort);
};

// FUNCTION: 0x00A40B40
int CNetLayerInternal::ParseAddressString(char* text, int* outKind, unsigned int* outAddress, void* unused, unsigned int* outPort)
{
    unsigned int a, b, c, d;
    char buf[32];
    char* cp;
    int n = FID_conflict__sscanf(text, "%lu.%lu.%lu.%lu:%lu", &a, &b, &c, &d, outPort);
    char* s = text;
    char* dst = buf - (int)text;
    char ch;
    do {
        ch = *s;
        dst[(int)s] = ch;
        s = s + 1;
    } while (ch != '\0');
    cp = strtok(buf, ":");
    if (n == 5) {
        *outKind = 1;
        *outAddress = inet_addr(cp);
        return 1;
    }
    return 0;
}
