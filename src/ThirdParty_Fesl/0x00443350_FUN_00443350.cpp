struct FeslObject {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    void FUN_004432C0(void* packet, const unsigned char* data);
    void FUN_00443350(const unsigned char** packets, unsigned count);
};
extern int PTR_FUN_00AE5858;
struct LocalPacket { int vtable; int unused; int zero1, zero2, seven, zero3; };

// FUNCTION: 0x00443350
void FeslObject::FUN_00443350(const unsigned char** packets, unsigned count) {
    if (packets) {
        for (unsigned i = 0; i < count; ++i) {
            LocalPacket local;
            local.vtable = (int)&PTR_FUN_00AE5858;
            local.zero1 = 0;
            local.zero2 = 0;
            local.seven = 7;
            local.zero3 = 0;
            FUN_004432C0(&local, packets[i]);
        }
    }
}
