typedef int (__thiscall *VirtualValue)(void*);
// Checks whether the wrapped object's virtual value equals the argument.
// FUNCTION: 0x00982E20
bool __fastcall FUN_00982E20(void* self, void*, int value) {
    if (((void**)self)[2] && ((VirtualValue*)(*(void**)((void**)self)[2]))[2](((void**)self)[2]) == value)
        return true;
    return false;
}
