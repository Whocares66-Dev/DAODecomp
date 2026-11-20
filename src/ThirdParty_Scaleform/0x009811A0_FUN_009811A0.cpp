struct GASAsFunctionObject;
typedef void (__fastcall *RefAdd)(void*);
typedef void (__fastcall *RefRelease)(void*, int);
typedef int (__fastcall *GetValue)(void*);
int __fastcall FUN_00981120(void*);
struct GASAsFunctionObject { int FUN_009811A0(int*, void**); };
// Gets the function value and optionally retains its object.
// FUNCTION: 0x009811A0
int GASAsFunctionObject::FUN_009811A0(int* args, void** out) {
    void** obj = (void**)FUN_00981120(this);
    if (obj) ((RefAdd*)((void**)obj)[2])[0](obj);
    int result = 0;
    if (obj) result = ((GetValue*)obj[0])[23](obj);
    if (out) {
        if (obj) ((RefAdd*)obj[2])[0](obj);
        if (*out) ((RefRelease*)((void**)*out)[2])[1](*out, 0);
        *out = obj;
    }
    if (!result) result = args[6];
    if (obj) ((RefRelease*)obj[2])[1](obj, 0);
    return result;
}
