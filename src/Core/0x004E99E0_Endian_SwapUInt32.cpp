class Endian { public: static void SwapUInt32(void* p); };
// FUNCTION: 0x004E99E0
void Endian::SwapUInt32(void* p) {
    unsigned int& v = *(unsigned int*)p;
    v = ((v << 16 | (v & 0xff00)) << 8) | ((v >> 8) & 0xff00) | ((unsigned char*)p)[3];
}
