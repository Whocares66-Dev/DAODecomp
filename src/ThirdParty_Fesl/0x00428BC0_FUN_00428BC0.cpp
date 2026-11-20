struct FeslPacket {
    int pad0[6];
    int type;
    int pad1[3];
    int state;

    void FUN_0041FE20();
};

// FUNCTION: 0x00428BC0
void __stdcall FUN_00428BC0(FeslPacket* packet)
{
    packet->FUN_0041FE20();
    packet->type = 0x524c5354;
    packet->state = 3;
}
