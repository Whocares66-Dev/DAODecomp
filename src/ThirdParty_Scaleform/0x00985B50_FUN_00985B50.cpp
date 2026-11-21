struct GRefCountBaseImpl;

struct RefCountDispatch {
    void (__fastcall *addRef)(GRefCountBaseImpl*, int);
    void (__fastcall *release)(GRefCountBaseImpl*, int);
};

struct GRefCountBaseImpl {
    virtual ~GRefCountBaseImpl();
    int unk4;
    RefCountDispatch* unk8;
    void* unkC;
};

struct GFxTextImageDesc : GRefCountBaseImpl {};
struct GFxTextHTMLImageTagDesc : GFxTextImageDesc {};

template<class T>
struct GPtr {
    T* p;

    GPtr() : p(0) {}

    __forceinline GPtr& reset() {
        p = 0;
        return *this;
    }

    ~GPtr() {
        if (p)
            p->unk8->release(p, 0);
    }
};

typedef GPtr<GFxTextHTMLImageTagDesc> ImagePtr;

struct GFxTextFormat : GRefCountBaseImpl {
    int unk10, unk14;
    ImagePtr image;
    int unk1C, unk20, unk24;
    unsigned short unk28, flags;

    __forceinline unsigned char hasImage() const { return (flags >> 9) & 1; }
    GFxTextHTMLImageTagDesc* FUN_00985B50() const;
};

// Returns the stored HTML image tag descriptor when its format flag is set.
// FUNCTION: 0x00985B50
GFxTextHTMLImageTagDesc* GFxTextFormat::FUN_00985B50() const {
    return (hasImage() ? image : ImagePtr().reset()).p;
}
