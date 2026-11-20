typedef void* (__thiscall *GetObject)(void*);
typedef void (__thiscall *Acquire)(void*);
typedef bool (__thiscall *Invoke)(void*, int, int, int);
typedef void (__fastcall *Release)(void*, int);

class GFxASCharacter {
public:
    bool FUN_0097BC90(int a, int b, int c);
};

// Calls through a retrieved object's interface while holding a reference.
// FUNCTION: 0x0097BC90
bool GFxASCharacter::FUN_0097BC90(int a, int b, int c)
{
    char* base = (char*)this - 0x6c;
    void* object = (*(GetObject**)(base))[0x36](base);
    if (object) {
    char* p = (char*)object;
    (*(Acquire**)(p + 8))[0](p);
    bool result = (*(Invoke**)(p + 0x10))[7](p + 0x10, a, b, c);
    (*(Release**)(p + 8))[1](p, 0);
    return result;
    }
    return false;
}
