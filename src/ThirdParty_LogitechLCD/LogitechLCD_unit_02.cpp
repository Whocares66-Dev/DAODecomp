class CLCDBase
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual int *GetAddress_0x4();
    int FUN_00897DF0();
};

// Returns the value at the address supplied by virtual slot 0x20.
// From src/ThirdParty_LogitechLCD/0x00897DF0_FUN_00897DF0.cpp
// FUNCTION: 0x00897DF0
int CLCDBase::FUN_00897DF0()
{
    return *GetAddress_0x4();
}

#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
#include <stddef.h>
__forceinline void *operator new(size_t, void *p)
{
    return p;
}
// Owns the raw storage until construction succeeds. The short scope ends
// exception cleanup before the virtual initialization calls.
struct Allocation
{
    void *p;
    __forceinline Allocation(void *v) : p(v)
    {
    }
    __forceinline ~Allocation()
    {
        if (p)
            ::operator delete(p);
    }
    __forceinline void release()
    {
        p = 0;
    }
};
class CLCDText
{
  public:
    virtual void v0();
    virtual void Initialize();
    virtual void v2();
    virtual void SetOrigin(int, int);
    virtual void v4();
    virtual void v5();
    virtual void SetSize(int, int);
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void SetLogicalOrigin(int, int);
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void SetDword_0x2c(int);
    virtual void v22();
    virtual void v23();
    virtual void SetDword_0x30(int);
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void SetFont(const wchar_t *);
    virtual void SetFontPointSize(int);
    virtual void SetFontWeight(int);
    virtual void v31();
    virtual void SetText(const wchar_t *);
    virtual void v33();
    virtual void SetWordWrap(int);
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void SetAlignment(unsigned);
    CLCDText();
    char pad[0x88];
};
class CLCDStreamingText : public CLCDText
{
  public:
    CLCDStreamingText();
    void FUN_00899E40(const wchar_t *);
    void FUN_00424050(int);
    void FUN_00899FE0(int);
    void FUN_00899FF0(int);
    void SetText(const wchar_t *);
    void SetGapText(const wchar_t *);
    void SetFontPointSize(int);
    void SetFontWeight(int);
    char extra[0x18];
};
#include "CGameEffect.h"

class CLCDCollection
{
  public:
    void AddObject(CLCDText *);
    CLCDText *FUN_00897E10(int, int, unsigned, int, int);
};
// Creates and configures a text object and adds it to the collection.
// From src/ThirdParty_LogitechLCD/0x00897E10_FUN_00897E10.cpp
// FUNCTION: 0x00897E10
CLCDText *CLCDCollection::FUN_00897E10(int kind, int size, unsigned align, int width, int lines)
{
    CLCDText *text = 0;
    int height = 13, point = 8, origin = -1;
    switch (kind)
    {
    case 0: {
        CLCDStreamingText *p;
        {
            Allocation a(::operator new(sizeof(CLCDStreamingText)));
            _ReadWriteBarrier();
            p = new (a.p) CLCDStreamingText;
            a.release();
        }
        _ReadWriteBarrier();
        p->Initialize();
        p->SetOrigin(0, 0);
        p->FUN_00899E40(L"Microsoft Sans Serif");
        p->FUN_00899FE0(align);
        p->CLCDStreamingText::SetText(L" ");
        p->SetGapText(L"       ");
        ((CGameEffect *)p)->SetInvalidWord(7);
        p->FUN_00424050(7);
        p->FUN_00899FF0(2000);
        if (size == 0)
        {
            height = 12;
            point = 7;
            origin = -3;
        }
        else if (size == 1)
        {
            height = 13;
            point = 8;
            origin = -1;
        }
        else if (size == 2)
        {
            p->CLCDStreamingText::SetFontWeight(700);
            height = 20;
            point = 12;
            origin = -2;
        }
        p->SetSize(width, height);
        p->CLCDStreamingText::SetFontPointSize(point);
        p->SetLogicalOrigin(0, origin);
        p->SetDword_0x30(0);

        text = p;
        break;
    }
    case 1: {
        CLCDText *q;
        {
            Allocation a(::operator new(sizeof(CLCDText)));
            _ReadWriteBarrier();
            q = new (a.p) CLCDText;
            a.release();
        }
        _ReadWriteBarrier();
        q->Initialize();
        q->SetOrigin(0, 0);
        q->SetFont(L"Microsoft Sans Serif");
        q->SetAlignment(align);
        q->SetDword_0x2c(2);
        q->SetText(L" ");
        if (size == 0)
        {
            height = lines * 12;
            point = 7;
            origin = -3;
        }
        else if (size == 1)
        {
            height = lines * 13;
            point = 8;
            origin = -1;
        }
        else if (size == 2)
        {
            q->SetFontWeight(700);
            height = lines * 20;
            point = 12;
            origin = -2;
        }
        q->SetSize(width, height);
        q->SetFontPointSize(point);
        q->SetLogicalOrigin(0, origin);
        q->SetDword_0x30(1);
        if (lines > 1)
            q->SetWordWrap(1);

        text = q;
        break;
    }
    default:
        return 0;
    }
    AddObject(text);
    return text;
}

#include "GraphicsStructures/StreamDataXMLBuilder.h" // verified class header (tools/adopt.py)

struct CEzLcdPage
{
    GraphicsStructures::StreamDataXMLBuilder *GetObjectW(int objectId);
    int FUN_00898460(int objectId, int indexType);
};

// From src/ThirdParty_LogitechLCD/0x00898460_FUN_00898460.cpp
// FUNCTION: 0x00898460
int CEzLcdPage::FUN_00898460(int objectId, int indexType)
{
    if (indexType != 0)
    {
        GraphicsStructures::StreamDataXMLBuilder *object = GetObjectW(objectId);
        if (object != 0)
        {
            object->GraphicsStructures::StreamDataXMLBuilder::SetIndexType(indexType);
            return 0;
        }
    }
    return 0x80004005;
}

#include <intrin.h>
extern int DAT_00C3FAD4;
extern int (*volatile *DAT_00C4DAE4)();
extern int FUN_00908ED7();
// Initializes the LCD interface when available.
// From src/ThirdParty_LogitechLCD/0x00908F6F_FUN_00908F6F.cpp
// FUNCTION: 0x00908F6F
int FUN_00908F6F()
{
    if (DAT_00C3FAD4)
        return 0x4df;
    if (FUN_00908ED7())
    {
        DAT_00C3FAD4 = 1;
        _ReadWriteBarrier();
        int (*f)() = *DAT_00C4DAE4;
        return f();
    }
    return 0x6ba;
}

extern void FUN_00908EB5();
// Shuts the LCD interface down when it was started.
// NONMATCHING: 25 bytes differ; the table slot is loaded into ecx/eax before push esi and called through the register (exe: call [eax+4])
// FUNCTION: 0x00908F9E
int FUN_00908F9E()
{
    if (!DAT_00C3FAD4)
        return 0;
    int result = DAT_00C4DAE4[1]();
    FUN_00908EB5();
    DAT_00C3FAD4 = 0;
    return result;
}
