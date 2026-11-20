namespace DirtySDK {
int __cdecl NetConnStatus(int, int, void*, int);
}
extern unsigned char DAT_00c1dbb8[16];
extern char DAT_00c1dbd0[14];
namespace DirtySDK {
// FUNCTION: 0x00447F60
char* NetConnGetMacAddressString() {
    if (!DAT_00c1dbd0[0] && NetConnStatus('macx', 0, DAT_00c1dbb8, 16) > 0) {
        DAT_00c1dbd0[0] = '$';
        for (int i = 0; i < 6; ++i) {
            DAT_00c1dbd0[2*i+1] = "0123456789abcdefrecvthread"[DAT_00c1dbb8[i] >> 4];
            DAT_00c1dbd0[2*i+2] = "0123456789abcdefrecvthread"[DAT_00c1dbb8[i] & 15];
        }
        
        DAT_00c1dbd0[13] = 0;
    }
    return DAT_00c1dbd0;
}
}



