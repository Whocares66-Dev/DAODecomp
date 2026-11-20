class GFxFontResource {
public:
    int pad0[6];
    void* unk18;
    int unk1C;
    void FUN_0095EA00(void** __restrict out);
};

// Retains the resource and copies its two-word handle to the output.
// FUNCTION: 0x0095EA00
void GFxFontResource::FUN_0095EA00(void** __restrict out)
{
    void* resource = unk18;
    if (resource) {
        typedef void (__thiscall *Retain)(void*, int);
        (*(Retain**)resource)[1](resource, unk1C);
    }
    out[0] = unk18;
    out[1] = (void*)unk1C;
}



