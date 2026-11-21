#pragma once

struct Nested {
    char pad0[0x18];
    void* unk18;
    int pad1;
    int unk20;
};

struct CreatorArgs {
    int pad0[4];
    int unk10;
    int unk14;
    int unk18;
    int pad1;
    int unk20;
    int pad2;
    int unk28;
    int pad3[3];
    int unk38;
    int pad4[2];
    unsigned char unk44;
};

struct GFxResource { void Release(); };
struct Creator { void* FUN_009D0190(void*, int, void*, void*, void*, int); };

class GFxResourceData {
public:
    class DataInterface {
    public:
        virtual ~DataInterface() {}
        virtual void FUN_009CED30(void*);
        virtual void FUN_0095EB50(void*);
        virtual bool vfunction4(void*, void*, CreatorArgs*) = 0;
    };
};

class GFxGradientImageResourceCreator : public GFxResourceData::DataInterface {
public:
    virtual bool vfunction4(void*, void*, CreatorArgs*);
};
