struct FeslNode
{
    void FUN_00433210(int);
};
struct FeslObject
{
    int pad0;
    FeslObject *owner;
    int pad8[26];
    FeslNode *child;
    int pad74[47];
    void FUN_00433470();
};
// Forwards initialization to the nested FESL object at +0x30 when +0x70 is
// null.
// FUNCTION: 0x00433470
void FeslObject::FUN_00433470()
{
    FeslObject *p = owner;
    FeslNode *target = p->child;
    if (!target)
        target = (FeslNode *)((char *)p + 0x30);
    target->FUN_00433210(0x432010);
}
