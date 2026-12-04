#ifndef INC_GFXBUTTONCHARACTER_H
#define INC_GFXBUTTONCHARACTER_H

#include "GFxCharacter.h"
#include "GFxButton.h"

// GFxButtonCharacter: RTTI base GFxASCharacter (exe COL 0x00B893BC). Size 0xBC:
// operator new (push 0xBC) at 0x00971E90 before the constructor 0x009700C0.
// vftables: +0x00 0x00B4DDF4 (75 slots: the 72 of GFxASCharacter plus three new
// ones), +0x10 0x00B4DDE4, +0x6C 0x00B4DD84; the constructor stores all three.
// Members are those the constructor stores (zero-initialised dwords) and uses;
// the rest stays pad_XXXX.
class GFxButtonCharacter : public GFxASCharacter
{
  public:
    GFxButtonCharacterDef *pDef;                      // +0x98 constructor argument
    GFxScale9Grid *pScale9Grid;                       // +0x9C
    GTL::garray<GPtr<GFxCharacter> > RecordCharacter; // +0xA0
    GPoint<SInt> LastMousePos;                        // +0xAC (ctor 0x009700C0 stores +0xB0 before +0xAC via
                                                      // GPoint(0); Restart 0x00970540 stores +0xAC then +0xB0)
    GFxButtonRecord::MouseState MouseState;           // +0xB4
    GPtr<GASButtonObject> pASButtonObj;               // +0xB8

    GFxButtonCharacter(GFxButtonCharacterDef *def, GFxMovieDefImpl *pbindingDefImpl, GFxASCharacter *parent,
                       GFxResourceId id);                    // 0x009700C0
    ~GFxButtonCharacter();                                   // 0x00971A30
    void SetScale9Grid(const GFxScale9Grid *gr);             // 0x0096EBF0
    void SwitchState(GFxButtonRecord::MouseState prevState); // 0x00970900

    virtual const GFxScale9Grid *GetScale9Grid() const
    {
        return pScale9Grid;
    }
    virtual GRectF GetBounds(const Matrix &transform) const;             // 0x00971580
    virtual GRectF GetRectBounds(const Matrix &transform) const;         // 0x00971720
    virtual bool PointTestLocal(const GPointF &point, UInt8 mask) const; // 0x00970C60
    virtual GFxASCharacter *GetTopMostMouseEntity(const GPointF &point, bool testAll,
                                                  const GFxASCharacter *ignore);               // 0x00970730
    virtual void Display(GFxDisplayContext &context);                                          // 0x00970630
    virtual bool OnKeyEvent(const GFxEventId &id, int *mask);                                  // 0x009712E0
    virtual bool GetStandardMember(StandardMember member, GASValue *value, bool opcode) const; // 0x00971140
    virtual bool SetStandardMember(StandardMember member, const GASValue &value, bool opcode); // 0x00970A70
    virtual void PropagateScale9GridExists();                                                  // 0x009704E0
    virtual GFxCharacterDef *GetCharacterDef() const;
    virtual void SetStateChangeFlags(UInt8 flags);             // 0x00970C10 (GFxCharacter slot 39)
    virtual void Restart();                                    // 0x00970540
    virtual void AdvanceFrame(bool nextFrame, Float framePos); // 0x009705A0
    virtual bool IsTabable() const;
    virtual bool OnLosingKeyboardFocus(GFxASCharacter *newFocus,
                                       GFxFocusMovedType fmt); // 0x009703B0
    virtual void OnGettingKeyboardFocus();                     // 0x00970350
    virtual GASObject *GetASObject();                          // 0x0042F9C0
    virtual GASObject *GetASObject() const;                    // slot 53: the same bytes as slot 54 (0x0042F9C0)
    virtual ObjectType GetObjectType() const                   // slot 37: the exe's folded return 3 (0x004CE240)
    {
        return Object_Button;
    }
    virtual bool OnButtonEvent(const GFxEventId &id);
    virtual unsigned long GetStandardMemberBitMask() const; // 0x00970410
    virtual bool GetMember(GASEnvironment *penv, const GASString &name, GASValue *val);
    virtual GRectF GetFocusRect() const; // slot 51 0x00970F40
    virtual UInt GetCursorType() const;  // slot 72 0x00970420

    // Slots 73 and 74 of vftable 0x00B4DDF4, the button's own: the bounds of one
    // button record (0x00970DE0) and the union of the records shown in a mouse
    // state (0x00971870, 0 up .. 3 hit test); the library leaves them unnamed.
    virtual GRectF vf73(const Matrix &transform, UInt recordIndex) const; // slot 73 0x00970DE0
    virtual GRectF vf74(const Matrix &transform, UInt state) const;       // slot 74 0x00971870

    GRectF GetRectBoundsOfRecord(const Matrix &transform, UInt recordIndex) const; // 0x00970E90
};

typedef char GFxButtonCharacter_size[sizeof(GFxButtonCharacter) == 0xBC ? 1 : -1];
typedef char GFxButtonCharacter_pDef[offsetof(GFxButtonCharacter, pDef) == 0x98 ? 1 : -1];
typedef char GFxButtonCharacter_RecordCharacter[offsetof(GFxButtonCharacter, RecordCharacter) == 0xA0 ? 1 : -1];

#endif
