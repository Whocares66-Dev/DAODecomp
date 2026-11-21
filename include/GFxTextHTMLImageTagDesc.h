#pragma once

class GRefCountBaseImpl { public: GRefCountBaseImpl() throw(); virtual ~GRefCountBaseImpl() throw(); int pad04[3]; };

struct GMatrix2D { int words[6]; void SetIdentity() throw(); };

template<class T> class __declspec(novtable) GRefCountBase : public GRefCountBaseImpl {};

struct GFxTextImageDesc : GRefCountBase<GFxTextImageDesc> { public:
 int unk10,unk14,unk18,unk1C,unk20,unk24; GMatrix2D matrix;
 __forceinline GFxTextImageDesc() throw(); ~GFxTextImageDesc() throw();
};

struct GFxTextHTMLImageTagDesc : public GFxTextImageDesc {
public:
    virtual ~GFxTextHTMLImageTagDesc() throw();  // slot 0, 0x00986B10
    GFxTextHTMLImageTagDesc();
    int unk40,unk44,unk48,unk4C,unk50;
    unsigned char unk54;
};



