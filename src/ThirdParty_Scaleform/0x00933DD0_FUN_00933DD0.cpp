struct Array { int begin; int end; int pad8[2]; char** values; unsigned count; };
struct Inner { int pad0[2]; Array array; };
struct FUN_00933DD0_this {
    int pad0[8]; Inner* inner; int pad24; unsigned index;
    char* FUN_00933DD0(unsigned value);
};
// Returns the indexed entry in a segmented array after subtracting the argument.
// FUNCTION: 0x00933DD0
char* FUN_00933DD0_this::FUN_00933DD0(unsigned value)
{
    unsigned index = this->index - value;
    Array* a = &inner->array;
    unsigned limit = ((a->begin - a->end) >> 4) + (a->count - 1) * 32;
    char* result = 0;
    if (index <= limit)
        result = a->values[index >> 5] + (index & 31) * 16;
    return result;
}
