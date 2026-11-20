// Deletes the object at +0xac of the global instance and clears the pointer.
struct FeslObj { virtual void v0(); virtual void v1(); virtual void Destroy(int flags); };
struct FeslGlobal { char pad[0xac]; FeslObj* obj; };
extern FeslGlobal* DAT_00C1D9E4;

// FUNCTION: 0x0041F7F0
void FUN_0041F7F0()
{
    FeslObj** p = &DAT_00C1D9E4->obj;
    if (*p)
        (*p)->Destroy(1);
    *p = 0;
}
