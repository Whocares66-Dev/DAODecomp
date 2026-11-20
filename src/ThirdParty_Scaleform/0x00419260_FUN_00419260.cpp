typedef int (__fastcall *Callback)(void*);
extern Callback** DAT_00BF0DDC;

// Dispatches the global object's virtual function at slot 6.
// FUNCTION: 0x00419260
int FUN_00419260() {
    Callback** const p = DAT_00BF0DDC;
    Callback f = (*p)[6];
    return f(p);
}
