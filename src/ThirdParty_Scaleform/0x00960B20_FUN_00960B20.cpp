struct Buffer { int pad[2]; unsigned char* data; };
struct FUN_0095F310_Data {
    int pad0[2]; short a,b,c,d; int pad1[6];
    void SetDword_0x0(Buffer*);
    void FUN_0095F220(unsigned);
    void Convert(float*);
};
struct FUN_00960B20_Data {
    int pad[4]; Buffer* buffer; int unk14; int offset;
    void FUN_00960B20(int index, float* out);
};
// Reads a rectangle and converts its coordinates to floats.
// FUNCTION: 0x00960B20
void FUN_00960B20_Data::FUN_00960B20(int index, float* out) {
    FUN_0095F310_Data rect;
    rect.SetDword_0x0(buffer);
    int pos = offset + index * 8;
    unsigned char* p = buffer->data + pos + 4;
    unsigned v = (((p[3] << 8) | p[2]) << 8 | p[1]) << 8 | p[0];
    rect.FUN_0095F220(v);
    if (rect.a >= rect.c || rect.b >= rect.d) {
        rect.d = 0; rect.b = 0; rect.a = 0;
        p = buffer->data + pos + 2;
        rect.c = (p[1] << 8) | p[0];
    }
    rect.Convert(out);
}
