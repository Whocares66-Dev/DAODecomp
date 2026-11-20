struct Inner { int pad[4]; void FUN_009B3B70(int,int,int,int,int); };
struct Obj { int pad0[4]; Inner inner; int pad1[399]; void FUN_009B3D60(int,int,int); };
// FUNCTION: 0x009B3D60
void Obj::FUN_009B3D60(int id, int a, int b) {
    if ((unsigned)id <= 0xe4) {
        int byteIndex = id >> 3;
        int scaled = byteIndex << 3;
        int bitIndex = id - scaled;
        ((unsigned char*)this)[0x65c + byteIndex] &= (unsigned char)~(1 << bitIndex);
        inner.FUN_009B3B70(id, a, 0, 6, b);
    }
}
