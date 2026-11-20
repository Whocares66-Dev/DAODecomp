class GEvent { public: void PulseEvent(); };

// Pulses the event when an entry reports a ready state.
// FUNCTION: 0x00417ED0
void FUN_00417ED0(void** entries)
{
    unsigned i = 0;
    while (i < (unsigned)entries[1]) {
        void* entry = ((void**)entries[0])[i];
        void* object = ((void* (__thiscall *)(void*))(*(void***)entry)[2])(entry);
        if (((bool (__thiscall *)(void*))(*(void***)object)[1])(object)) {
            ((GEvent*)entries[2])->PulseEvent();
            return;
        }
        ++i;
    }
}
