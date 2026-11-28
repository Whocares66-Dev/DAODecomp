struct Ref;
struct RefTarget
{
    void *unk0;
    void(__fastcall *unk4)(Ref *, int);
};
struct Ref
{
    int unk0, unk4;
    RefTarget *unk8;
};
struct Source
{
    void FUN_00939640(Ref **, int);
};
struct Input
{
    int pad0[30];
    Source *unk78;
};
class GASObject
{
  public:
    GASObject(int);
    void vfunction16(Source **, Ref *);
    int pad0[12];
};
class GASExternalInterface : public GASObject
{
  public:
    static int vftable;
    static int vftable_at_10;
    GASExternalInterface(Input *);
};
// Initializes an external interface from the input's source and releases the
// acquired reference.
// FUNCTION: 0x009CB7B0
GASExternalInterface::GASExternalInterface(Input *input) : GASObject(0)
{
    *(int *)this = (int)&GASExternalInterface::vftable;
    *(int *)((char *)this + 0x10) = (int)&GASExternalInterface::vftable_at_10;
    Source **source = &input->unk78;
    (*source)->FUN_00939640((Ref **)&input, 0x1c);
    ((GASObject *)((char *)this + 0x10))->vfunction16(source, (Ref *)input);
    Ref *ref = (Ref *)input;
    if (ref)
        ref->unk8->unk4(ref, 0);
}
