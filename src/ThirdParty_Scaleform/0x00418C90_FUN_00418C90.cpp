class GMutex { public: int unk0[7]; void Lock(); void Unlock(); };
class GWaitCondition { public: int unk0[4]; void Notify(); };
class State { public: void* value; GMutex mutex; GWaitCondition condition; void FUN_00972C50(void** value); };
extern State* DAT_00C1D3E4;
// FUNCTION: 0x00418C90
void FUN_00418C90(void* input)
{
    void* value = input;
    State* state = DAT_00C1D3E4;
    GMutex* mutex = &state->mutex;
    mutex->Lock();
    state->FUN_00972C50(&value);
    if (state->value == 0 || *(int*)state->value == 0)
        state->condition.Notify();
    mutex->Unlock();
}
