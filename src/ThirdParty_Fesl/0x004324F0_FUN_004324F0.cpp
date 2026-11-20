typedef struct {
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
} FeslInterface;

typedef struct {
    char pad0[0x24];
    FeslInterface* unk24;
} FeslData;

typedef struct {
    int unk0;
    FeslData* unk4;
    void FUN_004324F0();
} FeslObject;

// Calls slot 0x10 on the interface at offset 0x24 when the data exists.
// FUNCTION: 0x004324F0
void FeslObject::FUN_004324F0()
{
    FeslData* data = unk4;
    if (data)
        data->unk24->vf10();
}


