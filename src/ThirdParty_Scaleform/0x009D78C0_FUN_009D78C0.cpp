struct Entry { unsigned short pad; unsigned short value; int tail; };
struct FUN_009D78C0 { int pad0[24]; unsigned size; int pad64[2]; Entry** chunks; void Set(unsigned index, unsigned short value); };
// FUNCTION: 0x009D78C0
void FUN_009D78C0::Set(unsigned index, unsigned short value) {
    if (index < size) chunks[index >> 6][index & 0x3f].value = value;
}
