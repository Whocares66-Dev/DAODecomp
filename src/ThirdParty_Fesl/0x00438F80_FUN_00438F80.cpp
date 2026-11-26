// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-

namespace Fesl {

class FeslUnknown_00422490 {
public:
    virtual ~FeslUnknown_00422490() {}
    virtual int vf04() = 0;
    virtual void* vf08(int) = 0;
    virtual void vf0C(void*) = 0;
};

class FeslUnknown_004384C0 {
public:
    ~FeslUnknown_004384C0();
};

class FeslUnknown_00438F80 : public FeslUnknown_00422490 {
public:
    FeslUnknown_00438F80();
    virtual ~FeslUnknown_00438F80() {}
    virtual int vf04();
    virtual void* vf08(int);
    virtual void vf0C(void*);

    FeslUnknown_004384C0 unk4;
};

// Scalar deleting destructor of FeslUnknown_00438F80 (vftable 0x00AE5664, base 0x00AE1A0C).
// FUNCTION: 0x00438F80 Fesl::FeslUnknown_00438F80::`scalar deleting destructor'
FeslUnknown_00438F80::FeslUnknown_00438F80() {}

}
