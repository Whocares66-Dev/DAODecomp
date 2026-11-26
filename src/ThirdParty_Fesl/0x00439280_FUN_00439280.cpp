// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-

namespace Fesl {

class FeslUnknown_00422490 {
public:
    virtual ~FeslUnknown_00422490() {}
    virtual int vf04() = 0;
    virtual void* vf08(int) = 0;
    virtual void vf0C(void*) = 0;
};

class FeslUnknown_00438500 {
public:
    ~FeslUnknown_00438500();
};

class FeslUnknown_00439280 : public FeslUnknown_00422490 {
public:
    FeslUnknown_00439280();
    virtual ~FeslUnknown_00439280() {}
    virtual int vf04();
    virtual void* vf08(int);
    virtual void vf0C(void*);

    FeslUnknown_00438500 unk4;
};

// Scalar deleting destructor of FeslUnknown_00439280 (vftable 0x00AE5674, base 0x00AE1A0C).
// FUNCTION: 0x00439280 Fesl::FeslUnknown_00439280::`scalar deleting destructor'
FeslUnknown_00439280::FeslUnknown_00439280() {}

}
