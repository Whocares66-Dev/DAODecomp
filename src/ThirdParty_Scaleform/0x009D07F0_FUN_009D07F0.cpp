namespace GMemory { void* __stdcall Alloc(unsigned int); }
struct State { char pad[0x58]; float* data; unsigned value; };
// Allocates a buffer if needed and copies 19 words into it.
// FUNCTION: 0x009D07F0
void __fastcall FUN_009D07F0(State* self, void*, const float* source, unsigned value)
{
    if (!self->data) self->data = (float*)GMemory::Alloc(0x4c);
    unsigned i = 0;
    do {
        self->data[i] = source[i];
        self->data[i+1] = source[i+1];
        self->data[i+2] = source[i+2];
        self->data[i+3] = source[i+3];
        self->data[i+4] = source[i+4];
        self->data[i+5] = source[i+5];
        self->data[i+6] = source[i+6];
        self->data[i+7] = source[i+7];
        i += 8;
    } while (i < 12);
    do { self->data[i] = source[i]; ++i; } while (i < 19);
    self->value = value;
}


