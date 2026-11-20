struct Packet {
    int pad0[4];
    __int64 size;
};
void __stdcall FUN_004432C0(Packet* packet, int unused);
// Forwards packets whose size is at least 65536.
// FUNCTION: 0x00443790
void __stdcall FUN_00443790(Packet* packet, int unused) {
    if (packet->size >= 65536)
        FUN_004432C0(packet, unused);
}
