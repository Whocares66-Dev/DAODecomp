struct GFxResource {
    virtual ~GFxResource() throw();
    volatile int unk4;
    int unk8[1];
    GFxResource() : unk4(1), unk8() {}
};
struct Image;
struct ImageVTable {
    void (__thiscall *AddRef)(Image*);
    void (__fastcall *Release)(Image*, int);
};
struct Image {
    int unk0, unk4;
    ImageVTable* vtable;
};
struct GFxImageResource : GFxResource {
    Image* unkC;
    int unk10, unk14, unk18;
    GFxImageResource(Image*, int) throw();
};
// Initializes an image resource and retains its image.
// FUNCTION: 0x00913D70
GFxImageResource::GFxImageResource(Image* image, int value) throw() : unkC(0), unk10(0), unk14(0) {
    if (image) image->vtable->AddRef(image);
    if (unkC) unkC->vtable->Release(unkC, 0);
    unkC = image;
    *(volatile int*)&unk18 = value;
}



