// Invokes the stored callback when present, passing the remaining arguments.
// FUNCTION: 0x0092FCD0
void FUN_0092FCD0(void** pair, int arg, int data)
{
    if (pair[0])
        ((void (__thiscall *)(void*, void*, int, void*))(*(void***)pair[0])[1])(pair[0], pair[1], arg, &data);
}
