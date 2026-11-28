struct T984FA0
{
    void Clear(int);
};
struct T98C350
{
    int unk0;
    int unk4;
    void FUN_0098C350(int);
};
struct Ref
{
    T98C350 *object;
    int index;
};
struct T98D650
{
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14(T984FA0 *);
    int unk4, unk8, unkC, unk10;
    void FUN_0098D650(Ref *, T984FA0 *);
};
// Clears the supplied allocation and removes a valid referenced entry.
// FUNCTION: 0x0098D650
void T98D650::FUN_0098D650(Ref *ref, T984FA0 *p)
{
    vf14(p);
    p->Clear(unk10);
    if (ref->object && ref->index >= 0 && ref->index < ref->object->unk4)
        ref->object->FUN_0098C350(ref->index);
}
