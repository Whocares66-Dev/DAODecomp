struct Node
{
    int unk0, unk4, unk8;
};
struct Context
{
    char pad[0x1cc];
    Node *unk1CC;
    Node *unk1D0;
};
struct Arg
{
    Context *context;
    unsigned char unk4;
};
void __fastcall FUN_009808A0(int *);
class GASObject
{
  public:
    bool vfunction13(Arg *, Node **, int, int);
};
class GASStageCtorFunction : public GASObject
{
  public:
    bool vfunction13(Arg *, Node **, int, int);
};
// Checks two stage names before forwarding to the base object.
// FUNCTION: 0x009BD320
bool GASStageCtorFunction::vfunction13(Arg *a, Node **b, int c, int d)
{
    Node **p = &a->context->unk1CC;
    bool equal;
    if (a->unk4 > 6)
        equal = *p == *b;
    else
    {
        if ((*b)->unk8 == 0)
            FUN_009808A0((int *)*b);
        equal = (*p)->unk8 == (*b)->unk8;
    }
    if (!equal)
    {
        Node **q = &a->context->unk1D0;
        if (a->unk4 > 6)
            equal = *q == *b;
        else
        {
            if ((*b)->unk8 == 0)
                FUN_009808A0((int *)*b);
            equal = (*q)->unk8 == (*b)->unk8;
        }
        if (!equal)
            return GASObject::vfunction13(a, b, c, d);
    }
    return true;
}
