// Forwards the call through slot 0x30 of the object at offset 0x24 when present.
// FUNCTION: 0x00432570
void __fastcall FUN_00432570(int* self)
{
    int* p = (int*)self[1];
    if (p) {
        int* object = (int*)p[9];
        ((void (__fastcall *)(int*))(*(int**)object)[12])(object);
    }
}
