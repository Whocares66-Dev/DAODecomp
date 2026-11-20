namespace GMemory { void* __stdcall Alloc(unsigned int size); }
struct AllocatedObject { int FUN_0090AE50(int arg); };
struct ResultHolder { int pad[6]; int value; };
// Allocates and constructs the object stored at +0x18.
// FUNCTION: 0x0090AEB0
void FUN_0090AEB0(ResultHolder* object, int arg)
{
    void* allocated = GMemory::Alloc(0x1018);
    int result;
    if (allocated != 0) result = ((AllocatedObject*)allocated)->FUN_0090AE50(arg);
    else result = 0;
    object->value = result;
}
