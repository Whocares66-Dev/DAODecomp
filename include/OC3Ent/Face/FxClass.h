#pragma once
// OC3Ent::Face::FxClass: FaceFX's run-time class record, 0x18 bytes, no
// virtuals. Size: every class's static class constructor allocates 0x18
// (FxActor 0x00A0B410, FxAnimSet 0x00A0B6F0: push 0x18; call FxAlloc) before
// the constructor 0x00A0DC40 (ret 0x14, five arguments), which stores:
//   +0x0 the FxName (FxName::FxName(const char*) 0x00A098E0), +0x4 the version
//   (word), +0x8 the base class, +0xC a child count (zeroed; the base's own
//   +0xC is incremented), +0x10 the object size (FxActor 0x60A4, FxAnimSet
//   0x20), +0x14 the object constructor function (FxActor 0x00A0B3A0, FxAnimSet
//   0x00A0B680).
// GetSize is the folded getter 0x0041F050 (mov eax, [ecx+0x10]);
// GetCurrentVersion 0x00A0DB80 reads the word at +4.
#include "OC3Ent/Face/FxName.h"
#include "OC3Ent/Face/FxObject.h"

namespace OC3Ent
{
namespace Face
{
class FxObject;
class FxClass
{
  public:
    static void Startup();                             // 0x00A0DD00
    static void Shutdown();                            // 0x00A0DD80
    static FxClass *FindClassDesc(const FxName &name); // 0x00A0DBC0
    static void *operator new(size_t size)
    {
        return FxAlloc(size);
    }
    static void operator delete(void *p, size_t size)
    {
        FxFree(p, size);
    }
    FxClass(const char *name, unsigned short version, FxClass *base, unsigned int size,
            FxObject *(*constructObject)());      // 0x00A0DC40
    const FxName &GetName() const;                // 0x0079AF30
    unsigned short GetCurrentVersion() const;     // 0x00A0DB80
    FxObject *ConstructObject() const;            // 0x00A0DB90
    bool IsSameType(const FxClass *other) const;  // 0x00A0DC30
    bool IsKindOf(const FxClass *ancestor) const; // 0x00A0DBA0
    unsigned int GetSize() const;                 // 0x0041F050

    FxName name;                    // +0x00
    unsigned short version;         // +0x04
    FxClass *base;                  // +0x08
    unsigned int numChildren;       // +0x0C
    unsigned int size;              // +0x10
    FxObject *(*constructObject)(); // +0x14
};
} // namespace Face
} // namespace OC3Ent

// Free functions defined in FxClass.cpp, declared here once for all users.
namespace OC3Ent
{
namespace Face
{
class FxClass;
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
} // namespace Face
} // namespace OC3Ent

namespace OC3Ent
{
namespace Face
{
} // namespace Face
} // namespace OC3Ent

namespace OC3Ent
{
namespace Face
{
} // namespace Face
} // namespace OC3Ent
