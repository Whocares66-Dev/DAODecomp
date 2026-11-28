struct FeslBlob
{
    void FUN_004311F0(int);
};
struct FeslNode
{
    void FUN_00433210(void (*callback)());
};
struct FeslParent
{
    char pad0[0x30];
    char pad30[0x40];
    FeslNode *child;
};
struct FeslObject
{
    int unk0;
    FeslParent *owner;
    int pad8[3];
    FeslBlob blob;
    int pad18[0x6c / 4];
    void FUN_00433420(unsigned int *);
};
void FUN_00432010();

// Tests a FESL value and initializes the embedded blob before forwarding it.
// FUNCTION: 0x00433420
void FeslObject::FUN_00433420(unsigned int *value)
{
    int size = value ? (int)((unsigned int)value & ((*value != 3) - 1)) : 0;
    blob.FUN_004311F0(size + 4);
    FeslNode *target = owner->child;
    if (target == 0)
        target = (FeslNode *)((char *)owner + 0x30);
    target->FUN_00433210(&FUN_00432010);
}
