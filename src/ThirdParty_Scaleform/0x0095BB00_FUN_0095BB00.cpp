// Candidate for 0x0095BB00 FUN_0095BB00. Check: python tools/daocheck.py <this file>

struct Wrapper;
struct Object;
struct Vec { float a, b, c, d; void FUN_0095BA50(Wrapper* obj); };
void __fastcall FUN_009D6050(Object* self, int, int a, int b, int c, float x, float y);

// Stand-in owner (class unknown): ints at +0..+8, two floats at +0xc/+0x10, a Vec array at +0x14, count at +0x18.
struct Owner_0095BB00 {
    int a, b, c;
    float x, y;
    Vec* vecs;
    unsigned count;
    void FUN_0095BB00(Wrapper* obj);
};

// Forwards a, b, c (minus one each) and the two floats to FUN_009D6050, then passes obj to each Vec in the array.
// FUNCTION: 0x0095BB00
void Owner_0095BB00::FUN_0095BB00(Wrapper* obj) {
    int a1 = a - 1;
    FUN_009D6050((Object*)obj, a1, a1, b - 1, c - 1, x, y);
    unsigned n = count;
    if (n > 0) {
        int off = 0;
        do {
            ((Vec*)((char*)vecs + off))->FUN_0095BA50(obj);
            off += 16;
            n--;
        } while (n != 0);
    }
}
