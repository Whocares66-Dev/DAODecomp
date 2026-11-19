#include <winsock2.h>

extern int DAT_00B58E00;

class CNetLayerInternal {
public:
    char pad0[0x44];
    int localAddressesFilled;
    int localAddressCount;
    char pad1[4];
    unsigned int localAddresses[511];
    int FillLocalAddressList(int kind);
};

// FUNCTION: 0x00A439E0
int CNetLayerInternal::FillLocalAddressList(int kind)
{
    char name[256];
    if (kind == DAT_00B58E00) {
        localAddressCount = 0;
        unsigned int addr = htonl(0x7f000001);
        localAddressCount = localAddressCount + 1;
        localAddresses[0] = addr;
        int i = 1;
        gethostname(name, 0xff);
        hostent* h = gethostbyname(name);
        if (h->h_addr_list[i] != 0) {
            unsigned int* out = &localAddresses[4];
            while (h->h_addr_list[i] != 0) {
                *out = *(unsigned int*)h->h_addr_list[i];
                localAddressCount = localAddressCount + 1;
                i = i + 1;
                out = out + 4;
            }
        }
        localAddressesFilled = 1;
        return 1;
    }
    return 1;
}
