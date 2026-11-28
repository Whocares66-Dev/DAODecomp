struct FeslNode
{
    void FUN_00433210(void (*)());
};
struct FeslObject
{
    int pad0;
    FeslObject *owner;
    int pad8[26];
    FeslNode *child;
    void FUN_00433400();
};
void FUN_00432080();
// Forwards a callback to the nested object, using the embedded object when
// needed.
// FUNCTION: 0x00433400
void FeslObject::FUN_00433400()
{
    FeslObject *p = owner;
    FeslNode *target = p->child;
    if (!target)
        target = (FeslNode *)((char *)p + 0x30);
    target->FUN_00433210(&FUN_00432080);
}
