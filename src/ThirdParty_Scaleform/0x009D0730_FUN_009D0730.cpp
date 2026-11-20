struct FUN_009D0730 {
    void Set(unsigned a, unsigned b, unsigned c, unsigned d);
};

// Copies four 32-bit values into the destination object.
// FUNCTION: 0x009D0730
void FUN_009D0730::Set(unsigned a, unsigned b, unsigned c, unsigned d) {
    *reinterpret_cast<unsigned*>(this) = a;
    *reinterpret_cast<unsigned*>(reinterpret_cast<char*>(this) + 4) = b;
    *reinterpret_cast<unsigned*>(reinterpret_cast<char*>(this) + 8) = c;
    *reinterpret_cast<unsigned*>(reinterpret_cast<char*>(this) + 12) = d;
}
