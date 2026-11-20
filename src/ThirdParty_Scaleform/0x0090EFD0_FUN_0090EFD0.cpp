namespace GMemory { void* __stdcall Alloc(unsigned size); }
struct FUN_0090EF60 {
    unsigned value;
    unsigned unk4;
    unsigned unk8;
    void Set(unsigned value, bool enabled);
};
void FUN_0090EF60::Set(unsigned value, bool enabled)
{
    this->value = value;
    if (enabled) this->value = value | 0x80000000;
}
// Allocates a block with a 16-byte header and initializes its fields.
// FUNCTION: 0x0090EFD0
FUN_0090EF60* __stdcall FUN_0090EFD0(unsigned size, unsigned field, unsigned value, bool enabled)
{
    FUN_0090EF60* result = (FUN_0090EF60*)GMemory::Alloc(size + 16);
    result->unk8 = field;
    result->unk4 = size;
    result->Set(value, enabled);
    return result;
}
