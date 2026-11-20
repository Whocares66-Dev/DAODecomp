struct GMemory { static void* __stdcall Alloc(unsigned int); static void __stdcall Free(void*); };
struct FUN_009DD370_Object { unsigned int count, capacity; int* data; void Resize(unsigned int, int); };
// Resizes the element buffer, discarding its previous contents when it grows.
// FUNCTION: 0x009DD370
void FUN_009DD370_Object::Resize(unsigned int requested, int extra)
{
    count = 0;
    if (requested > capacity) {
        if (data != 0) GMemory::Free(data);
        int total = extra + requested;
        capacity = total;
        data = total ? (int*)GMemory::Alloc(total * 4) : 0;
    }
    count = requested;
}






