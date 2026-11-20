struct Result { double FUN_00983A20(const void* value); };
struct Node { unsigned char type; int value; void FUN_00983360(); };
struct State { int unk0; Node* child; int unk8[4]; void* unk18; char* FUN_00983430(unsigned offset); };
#include <math.h>

// FUNCTION: 0x009304D0
void FUN_009304D0(State* self)
{
    double first = ((Result*)self->FUN_00983430(0))->FUN_00983A20(self->unk18);
    double second = ((Result*)self->FUN_00983430(1))->FUN_00983A20(self->unk18);
    double powered = pow(first, second);
    Node* node = self->child;
    if (node->type >= 5) node->FUN_00983360();
    node->type = 3;
    *(double*)((char*)node + 4) = powered;
}

