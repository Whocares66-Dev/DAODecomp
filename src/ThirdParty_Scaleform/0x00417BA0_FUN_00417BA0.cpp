class GEvent { public: void PulseEvent(); };
// Calls the callback and pulses the event if it succeeds.
// FUNCTION: 0x00417BA0
void FUN_00417BA0(void **pair)
{
    void *callback = pair[0];
    if (((bool (__thiscall *)(void *))(*(void ***)callback)[1])(callback))
        ((GEvent *)pair[1])->PulseEvent();
}
