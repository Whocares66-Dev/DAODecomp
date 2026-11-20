typedef void (__thiscall *Callback)(void*);

// Stores an object and flags, optionally invokes its callback, and clears the state.
// FUNCTION: 0x00980BA0
void __fastcall FUN_00980BA0(char* state, void*, void* object, unsigned char flags)
{
    state[8] = flags;
    *(void**)state = object;
    if (!(flags & 2) && object)
        (**(Callback**)((char*)object + 8))(object);
    *(int*)(state + 4) = 0;
}
