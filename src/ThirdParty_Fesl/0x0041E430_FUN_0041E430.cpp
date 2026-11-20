typedef void (__thiscall *Callback)(void*, int, int*);
typedef void (__thiscall *Release)(void*);

// Notifies both available connections and invokes their associated callbacks.
// FUNCTION: 0x0041E430
void __fastcall FUN_0041E430(char* self)
{
    int result = -205;
    if (*(char**)(self + 0xe0)) {
        void* p = *(void**)(*(char**)(self + 0xe0) + 0x33c0);
        (*(Callback**)p)[2](p, 0, &result);
        p = *(void**)(self + 0xdc);
        (*(Release**)p)[5](p);
    }
    if (*(char**)(self + 0xf4)) {
        void* p = *(void**)(*(char**)(self + 0xf4) + 0x33c0);
        (*(Callback**)p)[2](p, 0, &result);
        p = *(void**)(self + 0xf0);
        (*(Release**)p)[5](p);
    }
}

