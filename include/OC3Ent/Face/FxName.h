#pragma once
// OC3Ent::Face::FxName: 4-byte interned string handle, no virtuals.
// Proven by FxNamedObject (+4, 4 bytes), FxLinkFn::Param (+0, 4 bytes),
// member_witness (+0x0000 dword write at 0x00A098E8), and FxName::~FxName
// (0x00A09A90). The handle points at a name-table slot holding an FxRefString
// (refcount +4, FxString +8): ~FxName 0x00A09A90 and operator= 0x00A099C0 read
// the slot's FxRefString and release it through its FxClass size. NullName
// (0x00C3FD2C) is the shared empty name: the default constructor 0x00A08BA0
// copies its slot pointer, and FxNamedObject::FxNamedObject 0x00A12B60
// copy-constructs its name from it (push 0x00C3FD2C; call 0x00A08BC0).
namespace OC3Ent
{
namespace Face
{
class FxString;
class FxRefString;
class FxName
{
  public:
    FxName(const char *text);                // 0x00A098E0
    FxName();                                // 0x00A08BA0
    FxName(const FxName &other);             // 0x00A08BC0
    ~FxName();                               // 0x00A09A90
    FxName &operator=(const FxName &other);  // 0x00A099C0
    const char *GetCString();                // 0x00A09010
    bool operator==(const char *text) const; // 0x00A08FE0
    FxName &operator=(const char *text);     // 0x00A09900
    FxString &GetAsString();                 // 0x00A08BE0
    void SetName(const char *);              // 0x00A09490

    // Inlined at the comparison sites (FxActor::FindActor 0x00A0A6B0,
    // MountAnimSet 0x00A0A930, UnmountAnimSet 0x00A0B1D0): an unset handle is
    // replaced by NullName's slot; the other name's slot is read before the
    // replaced slot is dereferenced (MountAnimSet's default-group test).
    __forceinline bool operator==(const FxName &other) const
    {
        if (entry)
        {
            return *entry == *other.entry;
        }
        else
        {
            entry = NullName.entry;
            FxRefString **p = other.entry;
            return *entry == *p;
        }
    }

    enum NullNameTag
    {
        kNullName
    };
    __forceinline explicit FxName(NullNameTag)
    {
    }

    static FxName NullName; // 0x00C3FD2C

    mutable FxRefString **entry; // +0x0 the name-table slot
};
} // namespace Face
} // namespace OC3Ent

typedef char FxName_size[sizeof(OC3Ent::Face::FxName) == 4 ? 1 : -1];

// Free functions defined in FxName.cpp, declared here once for all users.
namespace OC3Ent
{
namespace Face
{
class FxString;
} // namespace Face
} // namespace OC3Ent

bool FUN_00A08D30(::OC3Ent::Face::FxString &, ::OC3Ent::Face::FxString &);

namespace OC3Ent
{
namespace Face
{
void FUN_00A09B50();
} // namespace Face
} // namespace OC3Ent

namespace OC3Ent
{
namespace Face
{
void FUN_00A09BB0();
} // namespace Face
} // namespace OC3Ent
