// Deletes the object at +0x94 of the global instance (virtual deleting destructor, slot 2) and clears the pointer.
struct FeslObj { virtual void v0(); virtual void v1(); virtual void Destroy(int flags); };
struct FeslGlobal { char pad[0x94]; FeslObj* obj; };
extern FeslGlobal* DAT_00C1D9E4;

// FUNCTION: 0x0041F7B0
void FUN_0041F7B0()
{
    FeslObj** p = &DAT_00C1D9E4->obj;
    if (*p)
        (*p)->Destroy(1);
    *p = 0;
}
