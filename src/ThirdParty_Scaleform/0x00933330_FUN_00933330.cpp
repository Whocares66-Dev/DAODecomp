typedef void (__thiscall *Callback0)(void*);
typedef void (__fastcall *Callback1)(void*, int);
// Initializes a reference and its associated value, invoking reference callbacks.
// FUNCTION: 0x00933330
void* __fastcall FUN_00933330(void** self, void*, void* p, int value)
{
    self[0] = 0;
    if (p) {
        ((Callback0**)p)[2][0](p);
        if (self[0])
            ((Callback1**)self[0])[2][1](self[0], 0);
    }
    self[0] = p;
    *(char*)&self[1] = 1;
    self[2] = (void*)value;
    return self;
}

