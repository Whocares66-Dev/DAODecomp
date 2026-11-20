namespace DirtySDK { void __cdecl NetConnConnect(int, int, int); }
// Connects the network if needed, then updates the object's state.
// FUNCTION: 0x00431F70
void __fastcall FUN_00431F70(int* self, void*, int unused)
{
    int* object = (int*)self[1];
    if (object[0x74 / 4] != 5)
        DirtySDK::NetConnConnect(0, 0, 0);
    object = (int*)self[1];
    typedef void (__thiscall *Method)(int*, int, int);
    ((Method)(*(int**)object)[1])(object, 5, 0);
}
