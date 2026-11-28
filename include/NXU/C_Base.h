#pragma once
// NXU (the game's Collada exporter) node base. Size 0x18: the derived
// constructors store their own members from +0x18 on, and their constructors
// all call C_Base's 0x008CBDE0. Vftable 0x00B38C60, 3 slots (RTTI): slot 0
// deleting destructor 0x008CBE80, slot 1 GetKind 0x008CBE70 (returns 0x6F),
// slot 2 0x00738C90 (a shared `ret 8` stub taking two dwords). Members are the
// constructor's stores: four attribute-name lookups (call 0x008CBD80, a const
// char*) at +0x04..+0x10 and an atoi of the fifth (call 0x008E53BD ->
// strtol(s,0,10)) at +0x14.
namespace NXU
{
class C_Base
{
  public:
    virtual ~C_Base();
    virtual int GetKind(); // slot 1, 0x008CBE70
    virtual void setText(int,
                         int); // slot 2, 0x00738C90 (a no-op in the base; the library names
                               // the slot setText from C_IntArray, C_FloatArray, C_RigidBody)
    const char *attr04;        // +0x04
    const char *attr08;        // +0x08
    const char *attr0C;        // +0x0C
    const char *attr10;        // +0x10
    int value14;               // +0x14
};
typedef char C_Base_size[sizeof(C_Base) == 0x18 ? 1 : -1];
} // namespace NXU
