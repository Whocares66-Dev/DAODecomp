#include <new>
class GWaitCondition
{
  public:
    int unk0;
    int unk4;
    GWaitCondition();
    ~GWaitCondition() throw();
};
namespace GMemory
{
void *__stdcall Alloc(unsigned int size);
}
class FUN_004182B0_Class
{
  public:
    FUN_004182B0_Class() throw();
};
// FUNCTION: 0x004185B0
GWaitCondition::GWaitCondition()
{
    int result;
    if (void *p = GMemory::Alloc(0x20))
    {
        result = (int)new (p) FUN_004182B0_Class();
    }
    else
    {
        result = 0;
    }
    unk0 = result;
}
