struct FUN_00426AE0Class {
    int pad0[2];
    void* unk8;
    int pad0C[3];
    unsigned char unk18;
    int Send(int* packet);
};
namespace DirtySDK { int ProtoAriesSend(void* self, int a, int b, int c, int d); }
// FUNCTION: 0x00426AE0
int FUN_00426AE0Class::Send(int* packet) {
    if (!unk18) return -205;
    return DirtySDK::ProtoAriesSend(unk8, packet[0], packet[1], packet[2], packet[3]);
}
