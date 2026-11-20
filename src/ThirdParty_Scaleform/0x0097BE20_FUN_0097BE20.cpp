typedef void* (__thiscall *GetObject)(void*);
typedef void (__thiscall *Acquire)(void*);
typedef void (__fastcall *Release)(void*, int);
typedef bool (__thiscall *Invoke)(void*, void*, void*);

class GFxASCharacter {
public:
    bool FUN_0097BE20(void* a, void* b);
};

// Calls the wrapped object's operation while holding a reference.
// FUNCTION: 0x0097BE20
bool GFxASCharacter::FUN_0097BE20(void* a, void* b)
{
    char* base = (char*)this - 0x6c;
    void* obj = (*(GetObject**)base)[0x36](base);
    if (obj) {
        char* p = (char*)obj;
        (*(Acquire**)(p + 8))[0](obj);
        bool result = (*(Invoke**)(p + 0x10))[0x16](p + 0x10, a, b);
        (*(Release**)(p + 8))[1](obj, 0);
        return result;
    }
    return false;
}

