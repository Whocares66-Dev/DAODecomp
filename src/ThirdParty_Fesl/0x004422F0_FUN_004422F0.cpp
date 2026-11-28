#include <string.h>
namespace Physics
{
struct MemoryReadStream
{
    void vfunction8(int);
};
} // namespace Physics
struct Node
{
    Node *volatile next;
    Node *volatile prev;
    volatile int unk8;
    volatile int unkC;
};
typedef struct
{
    int unk0;
    Node node;
    int unk14;
    Physics::MemoryReadStream stream;
} Layout;
// Initializes the embedded list and the object at offset 0x18.
// FUNCTION: 0x004422F0
Layout *__fastcall FUN_004422F0(Layout *self, void *, int arg)
{
    memset(&self->node, 0, 16);
    self->unk14 = 0;
    self->stream.vfunction8((volatile int &)arg);
    self->node.prev = &self->node;
    self->node.next = &self->node;
    self->node.unk8 = 0;
    *(char *)&self->node.unkC = 0;
    self->unk14 = 0;
    return self;
}
