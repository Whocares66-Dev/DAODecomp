struct RefThingCtor
{
    int FUN_00983240(int);
};
struct State
{
    int pad0;
    char *output;
    int pad8[4];
    unsigned position;
    int limit;
    char *FUN_00983430(unsigned);
};
struct Output
{
    void FUN_00983360();
};

void FUN_009A4920(int, int);
// Forwards the current state entry to an output buffer, then parses from offset
// 0x78.
// FUNCTION: 0x009A4A20
void FUN_009A4A20(State *self)
{
    if (self->limit >= 1)
    {
        int value = ((RefThingCtor *)self->FUN_00983430(0))->FUN_00983240(self->position);
        Output *out = (Output *)self->output;
        out->FUN_00983360();
        *(char *)out = 0;
        FUN_009A4920(self->position + 0x78, value);
    }
}
