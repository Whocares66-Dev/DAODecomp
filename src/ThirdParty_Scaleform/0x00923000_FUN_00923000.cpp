struct Color { unsigned char r,g,b,a; };
struct FUN_00923000_Object {
    int unk0; int unk4; Color unk8; unsigned flags;
    Color* FUN_00923000(Color* out);
};
// Copies the stored color when enabled, or a zero color otherwise.
// FUNCTION: 0x00923000
Color* FUN_00923000_Object::FUN_00923000(Color* out) {
    Color zero;
    Color* source;
    if (flags & 0x20) source = &unk8;
    else { zero.b = 0; zero.g = 0; zero.r = 0; zero.a = 0; source = &zero; }
    *out = *source; return out;
}


