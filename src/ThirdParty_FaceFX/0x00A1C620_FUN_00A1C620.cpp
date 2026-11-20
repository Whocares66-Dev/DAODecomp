typedef struct {
    void FUN_00A0E2E0(int*);
    void* FUN_00A0E3C0(int*);
} Obj;
// Initializes a four-value chain and returns the object.
// FUNCTION: 0x00A1C620
Obj* FUN_00A1C620(Obj* obj, int* values)
{
    int local = 0;
    obj->FUN_00A0E2E0(&local);
    ((Obj*)((Obj*)((Obj*)obj->FUN_00A0E3C0(values))->FUN_00A0E3C0(values + 1))->FUN_00A0E3C0(values + 2))->FUN_00A0E3C0(values + 3);
    return obj;
}
