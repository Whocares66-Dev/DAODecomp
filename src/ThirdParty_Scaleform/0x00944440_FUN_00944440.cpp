struct Src {
    char pad0[0x10];
    float f10, f14, f18, f1c, f20, f24, f28, f2c, f30, f34, f38, f3c, f40, f44, f48, f4c, f50, f54, f58, f5c, f60;
    // Writes 19 floats of the object (skipping +0x28 and +0x34) to a buffer.
    void FUN_00944440(float* out);
};

// FUNCTION: 0x00944440
void Src::FUN_00944440(float* out)
{
    float* p = out;
    *p++ = f10;
    *p++ = f14;
    *p++ = f18;
    *p++ = f1c;
    *p++ = f20;
    *p++ = f24;
    *p++ = f2c;
    *p++ = f30;
    *p++ = f38;
    *p++ = f3c;
    *p++ = f40;
    *p++ = f44;
    *p++ = f48;
    *p++ = f4c;
    *p++ = f50;
    *p++ = f54;
    *p++ = f58;
    *p++ = f5c;
    *p++ = f60;
}
