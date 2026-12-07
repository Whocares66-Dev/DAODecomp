#pragma once
// OC3Ent::Face::FxLinkFn: 0x24 bytes, abstract (slot 8 is _purecall). Base
// FxNamedObject (name at +4). Size: its scalar deleting destructor 0x00A119B0
// frees 0x24; constructor 0x00A11950 writes +8..+0x20. Slots (vftable
// 0x00B574AC): 0 0x00A10D20 and 1 0x00A10D40 (class descriptor getters: they
// fill a static at 0x00C4BD6C on first use), 2 0x00A119B0 (scalar deleting
// destructor), 3 0x00455850 (Stub::NoOp_4), 4 0x004F9390
// (Stub::GetAddress_0x8), 5 0x0086A210 (Stub::GetDword_0x1C), 6 0x00A10D60, 7
// 0x00A10D80 (reads the float at element*8+4 of the +0x14 array), 8 _purecall.
// Members from the constructor and destructor 0x00A10CA0: +8 a 12-byte byte
// array (freed as (data, capacity): FxString), +0x14 an FxArray of 8-byte
// records (an FxName at +0 destroyed by FxName::~FxName 0x00A09A90, a float at
// +4: destroy loop 0x00A0CCF0), +0x20 a byte (0).
#include "OC3Ent/Face/FxNamedObject.h"
#include "OC3Ent/Face/FxArray.h"
#include "OC3Ent/Face/FxString.h"

namespace OC3Ent
{
namespace Face
{
class FxLinkFn : public FxNamedObject
{
  public:
    virtual FxClass *vf00(); // 0x00A10D20
    virtual void vf04();     // 0x00A10D40
    struct Param
    {
        FxName name;
        float value;
    };

    FxLinkFn();                             // 0x00A11950
    virtual ~FxLinkFn();                    // body 0x00A10CA0, deleting 0x00A119B0
    virtual void Serialize(FxArchive &arc); // 0x00455850
    virtual const FxString &vf10() const;   // 0x004F9390 (slot 4)
    virtual unsigned int vf14();            // 0x0086A210 (slot 5)
    virtual FxString &vf18(unsigned int);   // 0x00A10D60 (slot 6; takes the element index)
    virtual float vf1C(unsigned int);       // 0x00A10D80 (slot 7; returns the float of that element)
    virtual int vf20() = 0;

    FxString unk8;         // +0x8
    FxArray<Param> params; // +0x14
    char unk20;            // +0x20
    char pad_0021[3];
};
} // namespace Face
} // namespace OC3Ent

// Free functions defined in FxLinkFn.cpp, declared here once for all users.
namespace OC3Ent
{
namespace Face
{
class FxArchive;
} // namespace Face
} // namespace OC3Ent
namespace OC3Ent
{
namespace Face
{
class FxFaceGraphNode;
} // namespace Face
} // namespace OC3Ent
namespace OC3Ent
{
namespace Face
{
class FxName;
} // namespace Face
} // namespace OC3Ent

namespace OC3Ent
{
namespace Face
{
FxArchive & FUN_00A11620(FxArchive &, FxFaceGraphNode *&);
} // namespace Face
} // namespace OC3Ent

namespace OC3Ent
{
namespace Face
{
int GetLinkFunctionType(const FxName &);
} // namespace Face
} // namespace OC3Ent

namespace OC3Ent
{
namespace Face
{
void FUN_00A12450();
} // namespace Face
} // namespace OC3Ent

namespace OC3Ent
{
namespace Face
{
void FUN_00A12960();
} // namespace Face
} // namespace OC3Ent
