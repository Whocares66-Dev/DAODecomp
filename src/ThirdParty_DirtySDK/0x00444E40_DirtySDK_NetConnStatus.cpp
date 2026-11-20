namespace DirtySDK {
struct NetConnRef { int unk0; int state; };
extern NetConnRef *g_netConn;
int NetConnGetMacAddressNetbios(unsigned char*);
unsigned NetConnQueryLocalAddress();
#pragma pack(push, 1)
struct Mac { unsigned int a; unsigned short b; };
#pragma pack(pop)
struct MacBuffer { unsigned int a; unsigned short b; unsigned short pad; int rest[58]; };
// FUNCTION: 0x00444E40
int NetConnStatus(int selector, int value, void *buffer, int length) {

    if (selector == 'open') return g_netConn != 0;
    if (!g_netConn) return -1;
    if (selector == 'addr') return NetConnQueryLocalAddress();
    if (selector == 'bbnd') return 1;
    if (selector == 'conn') return g_netConn->state == 1 ? '+onl' : '-dsc';
    if (selector == 'macx') {
        MacBuffer mac;
        NetConnGetMacAddressNetbios((unsigned char*)&mac);
        *(Mac*)buffer = *(Mac*)&mac;

        return 1;
    }
    if (selector == 'onln') return g_netConn->state == 1;
    return selector == 'type' ? 4 : -1;
}
}



