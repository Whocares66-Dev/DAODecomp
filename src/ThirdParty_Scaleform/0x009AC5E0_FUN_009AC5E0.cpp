class GRefCountBaseImpl {
public:
    virtual ~GRefCountBaseImpl() throw();
    int pad[3];
    GRefCountBaseImpl();
    bool SetRefCountMode(unsigned int) throw();
};
class GFxASCSSFileLoader : public GRefCountBaseImpl {
public:
    virtual void vf0() = 0;
    int unk10, unk14, unk18;
    __forceinline GFxASCSSFileLoader() { SetRefCountMode(1); unk10 = 0; unk14 = 0; unk18 = 0; }
};
class GFxCSSFileLoaderAndParserImpl : public GFxASCSSFileLoader {
public:
    virtual void vf0();
    virtual void vf1();
    GFxCSSFileLoaderAndParserImpl();
};
// Constructs the CSS file loader and initializes its fields.
// FUNCTION: 0x009AC5E0
GFxCSSFileLoaderAndParserImpl::GFxCSSFileLoaderAndParserImpl() {}




