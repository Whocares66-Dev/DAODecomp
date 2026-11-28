#pragma once
#include "GFxTextDocView.h"
#include "GFxStyledText.h"

class CommandTarget
{
  public:
    virtual void Slot0();
    virtual void Slot1();
    virtual int Slot2(void *a, void *b);
};
class GFxTextDocView::DocumentText : public GFxStyledText
{
  public:
    explicit DocumentText(Ref *text) throw() : GFxStyledText(text)
    {
    }
    virtual void vf04(int, int, int);
    virtual void vf08(int, int, int);
    virtual void vf0C(int, int);
    virtual int Start(void *, void *);
    union {
        CommandTarget *target;
        struct
        {
            struct
            {
                void *slot0;
                void(__thiscall *slot1)(void *, int);
            } *vtable;
        } *unk2C;
    };
};
