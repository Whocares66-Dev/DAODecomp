// Forwards to the virtual method in slot 0x24 of the object at offset 0x98.
// FUNCTION: 0x00931880
void __fastcall FUN_00931880(char* object)
{
    void* target = *(void**)(object + 0x98);
    typedef void (__thiscall *Method)(void*);
    (*(Method**)target)[9](target);
}
