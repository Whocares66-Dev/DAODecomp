struct FaceFXRefPtr {
    void* ptr;
    FaceFXRefPtr(const FaceFXRefPtr& other);
    ~FaceFXRefPtr();
};
namespace OC3Ent { namespace Face { struct FxName { static FaceFXRefPtr NullName; }; } }

void* operator new(unsigned);
struct FaceFXExt { int unk0, unk4, unk8; FaceFXExt(unsigned size = 0) : unk0(0),unk4(0),unk8(0) { if (size) unk0 = (int)operator new(size); } ~FaceFXExt(); };
struct FaceFXEntry {
    int unk0;
    FaceFXRefPtr name;
    float f08, f0C, f10, f14, f18, f1C, f20;
    int i24, i28, i2C; FaceFXExt ext, ext2;
    FaceFXEntry();
};

// Default-initialises an entry: index -1, null name, zeroed floats.
// FUNCTION: 0x00A1B7E0
FaceFXEntry::FaceFXEntry() : unk0(-1), name(OC3Ent::Face::FxName::NullName), f08(0.0), f0C(0.0), f10(0.0), f14(0.0), f18(0.0), f1C(0.0), f20(0.0), i24(-1), i28(-1), i2C(0) {}
