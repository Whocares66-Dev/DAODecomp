extern "C" __declspec(dllimport) int __stdcall closesocket(unsigned int s);

extern int DAT_00B58E00;
extern int DAT_00B58DE4;
extern int DAT_00B58DE8;

class CNetLayerInternal {
public:
    int unk0;
    int sockets[0x40];
    int CloseUdpSockets(int kind);
};

// FUNCTION: 0x00A43810
int CNetLayerInternal::CloseUdpSockets(int kind)
{
    if (kind == DAT_00B58E00) {
        if (sockets[DAT_00B58DE4] != -1) {
            closesocket(sockets[DAT_00B58DE4]);
            sockets[DAT_00B58DE4] = -1;
        }
        if (sockets[DAT_00B58DE8] != -1) {
            closesocket(sockets[DAT_00B58DE8]);
            sockets[DAT_00B58DE8] = -1;
        }
        return 1;
    }
    return 0;
}
