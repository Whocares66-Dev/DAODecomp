struct Stream {
    virtual void f0();
    virtual unsigned short put(unsigned short);
    char pad[0x20]; wchar_t** unk24; char pad28[0xc]; int* unk34;
    __forceinline unsigned short write(unsigned short c) {
        if (*unk24 && *unk34 > 0) {
            --*unk34;
            wchar_t* p = *unk24;
            *unk24 = p + 1;
            *p = c;
            return c;
        }
        return put(c);
    }
};
struct Result { int unk0; int unk4; Stream* unk8; };
// Writes characters to a stream buffer and records failures in the result.
// FUNCTION: 0x00408840
void FUN_00408840(int unused, Result* out, int first, int flags, Stream* stream, const wchar_t* text, unsigned count) {
    while (count > 0) {
        if (!stream || stream->write(*text) == 0xffff) ((char*)&flags)[0] = 1;
        --count; ++text;
    }
    Result result = {first, flags, stream};
    *out = result;
}
