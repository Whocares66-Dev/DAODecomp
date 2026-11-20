class Holder {
public:
    void FUN_00920010(void* first, unsigned second);
    void FUN_00920070(void* first, unsigned second, void* value);
};

void __fastcall FUN_00920040(void** self, void*, void** value);

// Forwards setup and reference replacement to the holder.
// FUNCTION: 0x00920070
void Holder::FUN_00920070(void* first, unsigned second, void* value) {
    FUN_00920010(first, second);
    FUN_00920040((void**)this, value, (void**)value);
}
