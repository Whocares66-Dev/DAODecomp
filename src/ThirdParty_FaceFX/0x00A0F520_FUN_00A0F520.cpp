class FaceFXObject {
public:
    int unk00;
    int unk04;
    int pad08[2];
    unsigned int unk10;
    int pad14[5];
    char* unk28;
    void* FUN_00A0E2E0(void*);
    bool FUN_00A0EA20(const char*, unsigned short*);
    void FUN_00A0F0A0(const char*, unsigned short*);
    void FUN_00A0F490(const char*);
    unsigned short FUN_00A0F520(const char*, unsigned int, unsigned short);
};
// Reads or updates a name value according to the object version and mode.
// FUNCTION: 0x00A0F520
unsigned short FaceFXObject::FUN_00A0F520(const char* name, unsigned int update, unsigned short value) {
    unsigned int local = 0;
    if (unk10 >= 0x6a4) {
        if (unk04 == 4 || unk04 == 2 || unk04 == 3) {
            if ((unsigned char)update) {
                update = value;
                ((FaceFXObject*)(unk28 + 0x28))->FUN_00A0F0A0(name, (unsigned short*)&update);
            } else {
                ((FaceFXObject*)(unk28 + 0x18))->FUN_00A0F490(name);
            }
        }
        update = 0;
        ((FaceFXObject*)(unk28 + 0x28))->FUN_00A0EA20(name, (unsigned short*)&update);
        update = (unsigned short)update; return update;
    }
    FUN_00A0E2E0(&local);
    return (unsigned short)local;
}

