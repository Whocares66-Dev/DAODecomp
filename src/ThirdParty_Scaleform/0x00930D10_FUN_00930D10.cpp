// Forwards to virtual slot 0x40 of the object at offset 0x74.
// FUNCTION: 0x00930D10
void __fastcall FUN_00930D10(char* object)
{
    void* target = *(void**)(object + 0x74);
    void (__thiscall **vtable)(void*) = *(void (__thiscall ***)(void*))target;
    vtable[16](target);
}
