#include "Fesl/Allocator.h"
class FeslObject
{
  public:
    void FUN_00431710(int, int);
};
class FeslContext
{
  public:
    void FUN_00433890();
};
struct FeslInner
{
    char pad[8];
    FeslContext *context;
};
struct FeslOuter
{
    char pad[0x7c];
    FeslInner *inner;
};
class FeslOwner
{
  public:
    char pad[4];
    FeslOuter *outer;
    char pad8[8];
    FeslObject *object;
    void FUN_00433D40(int);
};
// Releases the owned object and notifies the associated context.
// FUNCTION: 0x00433D40
void FeslOwner::FUN_00433D40(int unused)
{
    if (object)
    {
        object->FUN_00431710(0, 0);
        Fesl::Allocator *allocator = Fesl::Allocator::GetInstance();
        allocator->vf08_Free(object, 0);
        object = 0;
    }
    ((FeslContext *)((char *)outer->inner->context + 4))->FUN_00433890();
}
