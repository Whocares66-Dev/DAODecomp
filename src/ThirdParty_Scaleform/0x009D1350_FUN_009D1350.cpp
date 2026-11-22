struct Data009D1350 {
    float f0;
    float v0[8]; int i0;
    float v1[8]; int i1;
    float v2[8]; int i2;
    float v3[8]; int i3;
    float v4[8]; int i4;
    float v5[8]; int i5;
    float v6[8]; int i6;
    float v7[8]; int i7;
    float v8[8]; int i8;
    int tail[2];
    Data009D1350& FUN_009D1350(const Data009D1350&);
};

// Copies the floating point groups and integer fields.
// FUNCTION: 0x009D1350
Data009D1350& Data009D1350::FUN_009D1350(const Data009D1350& src) {
    float x, y, z;
    f0 = src.f0;
    { x = src.v0[1]; y = src.v0[2]; z = src.v0[3];
      v0[0] = src.v0[0]; v0[1] = x; v0[2] = y; v0[3] = z; }
    { float a = src.v0[5], b = src.v0[6], c = src.v0[7];
      v0[4] = src.v0[4]; v0[5] = a; v0[6] = b; v0[7] = c; }
    i0 = src.i0;
    { x = src.v1[1]; y = src.v1[2]; z = src.v1[3];
      v1[0] = src.v1[0]; v1[1] = x; v1[2] = y; v1[3] = z; }
    { float a = src.v1[5], b = src.v1[6], c = src.v1[7];
      v1[4] = src.v1[4]; v1[5] = a; v1[6] = b; v1[7] = c; }
    i1 = src.i1;
    { x = src.v2[1]; y = src.v2[2]; z = src.v2[3];
      v2[0] = src.v2[0]; v2[1] = x; v2[2] = y; v2[3] = z; }
    { float a = src.v2[5], b = src.v2[6], c = src.v2[7];
      v2[4] = src.v2[4]; v2[5] = a; v2[6] = b; v2[7] = c; }
    i2 = src.i2;
    { x = src.v3[1]; y = src.v3[2]; z = src.v3[3];
      v3[0] = src.v3[0]; v3[1] = x; v3[2] = y; v3[3] = z; }
    { float a = src.v3[5], b = src.v3[6], c = src.v3[7];
      v3[4] = src.v3[4]; v3[5] = a; v3[6] = b; v3[7] = c; }
    i3 = src.i3;
    { x = src.v4[1]; y = src.v4[2]; z = src.v4[3];
      v4[0] = src.v4[0]; v4[1] = x; v4[2] = y; v4[3] = z; }
    { float a = src.v4[5], b = src.v4[6], c = src.v4[7];
      v4[4] = src.v4[4]; v4[5] = a; v4[6] = b; v4[7] = c; }
    i4 = src.i4;
    { x = src.v5[1]; y = src.v5[2]; z = src.v5[3];
      v5[0] = src.v5[0]; v5[1] = x; v5[2] = y; v5[3] = z; }
    { float a = src.v5[5], b = src.v5[6], c = src.v5[7];
      v5[4] = src.v5[4]; v5[5] = a; v5[6] = b; v5[7] = c; }
    i5 = src.i5;
    { x = src.v6[1]; y = src.v6[2]; z = src.v6[3];
      v6[0] = src.v6[0]; v6[1] = x; v6[2] = y; v6[3] = z; }
    { float a = src.v6[5], b = src.v6[6], c = src.v6[7];
      v6[4] = src.v6[4]; v6[5] = a; v6[6] = b; v6[7] = c; }
    i6 = src.i6;
    { x = src.v7[1]; y = src.v7[2]; z = src.v7[3];
      v7[0] = src.v7[0]; v7[1] = x; v7[2] = y; v7[3] = z; }
    { float a = src.v7[5], b = src.v7[6], c = src.v7[7];
      v7[4] = src.v7[4]; v7[5] = a; v7[6] = b; v7[7] = c; }
    i7 = src.i7;
    { x = src.v8[1]; y = src.v8[2]; z = src.v8[3];
      v8[0] = src.v8[0]; v8[1] = x; v8[2] = y; v8[3] = z; }
    { float a = src.v8[5], b = src.v8[6], c = src.v8[7];
      v8[4] = src.v8[4]; v8[5] = a; v8[6] = b; v8[7] = c; }
    i8 = src.i8;
    tail[0] = src.tail[0]; tail[1] = src.tail[1]; return *this;
}

