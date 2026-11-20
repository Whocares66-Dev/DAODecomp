struct Owner { void Release(void*); };
void FUN_00974D90(void* self, void* arg);
// FUNCTION: 0x009AF3C0
void __fastcall FUN_009AF3C0(void* self) {
    Owner* owner = (Owner*)*(void**)((char*)self + 0x10);
    if (owner) owner->Release(*(void**)((char*)self + 0x0C));
    *(void**)((char*)self + 0x0C) = 0;
}
