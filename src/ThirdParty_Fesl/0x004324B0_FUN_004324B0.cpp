// Invokes the virtual method at slot 0x24 on the nested object when present.
// FUNCTION: 0x004324B0
void __fastcall FUN_004324B0(int* p)
{
    int* inner = (int*)p[1];
    if (inner) {
        int* object = (int*)inner[9];
        typedef void (__thiscall *Method)(int*);
        (*(Method**)object)[9](object);
    }
}
