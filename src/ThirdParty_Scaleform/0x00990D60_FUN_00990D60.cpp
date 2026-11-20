typedef struct { void FUN_0098D590(int, int); } *ObjectPtr;

// Forwards two arguments to the object at +0x10, then calls virtual slot 1.
// FUNCTION: 0x00990D60
void __fastcall FUN_00990D60(void* self, void*, int a, int b)
{
    (*(ObjectPtr*)((char*)self + 0x10))->FUN_0098D590(a, b);
    (*(void (__thiscall ***)(void*, int))self)[1](self, 0x106);
}
