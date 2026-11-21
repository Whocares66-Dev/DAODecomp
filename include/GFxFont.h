#pragma once
class GRefCountBaseImpl {
public:
    virtual ~GRefCountBaseImpl() throw();
    int unk4, unk8, unkC;
};
template<class T> class GRefCountBase : public GRefCountBaseImpl { public: GRefCountBase(); };
class GFxFont : public GRefCountBase<GFxFont> {
public:
    GFxFont();
    virtual ~GFxFont() throw();
    virtual void vf04() = 0;
    virtual void vf08();
    virtual void vf0C() = 0;
    virtual void vf10() = 0;
    virtual void vf14() = 0;
    virtual void vf18() = 0;
    virtual void vf1C() = 0;
    virtual void vf20() = 0;
    virtual void vf24() = 0;
    virtual void vf28() = 0;
    virtual void vf2C() = 0;
    virtual void vf30() = 0;
    virtual int GetColumnCount();
    virtual void vf38() = 0;
    virtual bool vf3C();
    virtual void* vfunction17(void* value);
    void FUN_0090F2A0(const char* text);
    int unk10[4];
};

