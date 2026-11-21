#pragma once

class GRefCountBaseImpl {
public:
    virtual ~GRefCountBaseImpl();
    int base[3];
    GRefCountBaseImpl();
};


template<class T> class GRefCountBase : public GRefCountBaseImpl {};

struct GFxTextFilter : public GRefCountBase<GFxTextFilter> {
public:
    GFxTextFilter();
    unsigned char unk10, unk11, unk12, unk13;
    unsigned char unk14, unk15, unk16, unk17;
    unsigned short unk18, unk1A, unk1C, unk1E;
    volatile int unk20;
};





