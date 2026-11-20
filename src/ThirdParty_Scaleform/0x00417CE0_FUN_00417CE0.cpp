class GEvent { public: void PulseEvent(); };
typedef struct { void* unk0; unsigned unk4; GEvent* unk8; void** unkC; } Args;
typedef bool (__thiscall *Callback)(void*);

// Checks each registered object and pulses the event when all succeed.
// FUNCTION: 0x00417CE0
void FUN_00417CE0(Args* p)
{
    for (unsigned i = 0; i < p->unk4; ++i) {
        void* obj = p->unkC[i];
        if (!(*(Callback**)obj)[1](obj))
            return;
    }
    p->unk8->PulseEvent();
}
