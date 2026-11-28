#pragma once
#include "GRefCountBase.h"
struct ScaleformUnknown
{
    int FUN_009884B0();
};
struct Arg
{
    union {
        int pad[4];
        struct
        {
            int pad0[2];
            void(__thiscall **vt)(Arg *) throw();
            int padC;
        };
    };
    ScaleformUnknown *unk10;
};
struct Obj;
struct ObjOps
{
    int unk0;
    void(__fastcall *Release)(Obj *, int) throw();
};
struct Obj
{
    int unk0;
    int unk4;
    ObjOps *ops;
};
template <class T> struct ObjPtr
{
    T *p;
    ~ObjPtr() throw()
    {
        if (p)
            ((Obj *)p)->ops->Release((Obj *)p, 0);
    }
    void operator=(T *v) volatile
    {
        p = v;
    }
    void operator=(int v) volatile
    {
        p = (T *)v;
    }
    __forceinline T *const &operator->() const
    {
        return p;
    }
};

class GFxTextEditorKit : public GRefCountBase<GFxTextEditorKit>
{
  public:
    GFxTextEditorKit(Arg *p) throw();
    virtual ~GFxTextEditorKit() throw();

    ObjPtr<Arg> unk10;
    ObjPtr<Obj> unk14, unk18, unk1C;
    unsigned int unk20;
    volatile unsigned int unk24, unk28;
    volatile float unk2C, unk30, unk34, unk38;
    volatile short unk3C, unk3E;
    volatile float unk40, unk44, unk48;
    volatile int unk4C, unk50;
    volatile unsigned unk54, unk58, unk5C, unk60;
    union {
        unsigned short unk64;
        struct
        {
            unsigned short : 1;
            unsigned short selection : 1;
        };
        struct
        {
            unsigned int unk64Bit0 : 1;
        };
    };
    __forceinline bool Flag0() const
    {
        return unk64Bit0 ? true : false;
    }
    __forceinline bool Flag1() const
    {
        union {
            unsigned int word;
            struct
            {
                unsigned int : 1;
                unsigned int bit1 : 1;
            };
        } bits;
        bits.word = unk64;
        return bits.bit1 ? true : false;
    }
    __forceinline bool SelectionFlag() const
    {
        return selection ? true : false;
    }
    void FUN_00999880(unsigned int position, bool flag);
    virtual void FUN_0099A960(unsigned int mask);
};
