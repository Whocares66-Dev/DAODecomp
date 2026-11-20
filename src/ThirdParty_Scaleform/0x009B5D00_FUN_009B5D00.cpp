// Clears a table of 139 refcounted pointers: each slot's refcount is dropped, the object is
// freed through FUN_009802B0 when it reaches zero, and the slot is set to null.

struct RefCountedObj
{
    char pad0[0xc];
    int refCount;
};

void __fastcall FUN_009802B0(RefCountedObj* obj);

// FUNCTION: 0x009B5D00
void __fastcall FUN_009B5D00(RefCountedObj** slots)
{
    for (unsigned int i = 0; i < 0x8b; ++i)
    {
        RefCountedObj* obj = slots[i];
        if (--obj->refCount == 0)
            FUN_009802B0(obj);
        slots[i] = 0;
    }
}
