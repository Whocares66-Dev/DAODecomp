// Decrements a counter and invokes the callback when it reaches zero.
// FUNCTION: 0x009D6A40
void __fastcall FUN_009D6A40(int* p)
{
    if (--p[17] == 0) {
        int* object = *(int**)(*p + 0x14);
        ((void (__thiscall *)(int*))(*(int**)object)[28])(object);
        p[16] = 0;
    }
}
