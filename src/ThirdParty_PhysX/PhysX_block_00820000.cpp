
class NxControllerDesc
{
  public:
    virtual bool isValid() const;
    int pad0[10];
    float slopeLimit;
    float skinWidth;
    float stepOffset;
};

struct NxBoxControllerDesc
{
    int pad0[2];
    int unk08;
    int pad0C;
    double unk10;
    double unk18;
    double unk20;
    int unk28;
    float unk2C;
    float unk30;
    float unk34;
    int unk38;
    int unk3C;
    int unk40;
    int pad44;
    float unk48;
    float unk4C;
    float unk50;
    void vfunction2();
};

void operator delete(void *) throw();

class NxUserRaycastReport
{
  public:
    virtual ~NxUserRaycastReport()
    {
    }
    NxUserRaycastReport *DeletingDestructor(unsigned char flags);
};

// From src/ThirdParty_PhysX/0x00820EE0_FUN_00820EE0.cpp
// FUNCTION: 0x00820EE0 NxControllerDesc::isValid
bool NxControllerDesc::isValid() const
{
    if (slopeLimit < 0.0f)
        return false;
    if (stepOffset < 0.0f)
        return false;
    if (skinWidth < 0.0f)
        return false;
    return true;
}

// From src/ThirdParty_PhysX/0x00820F70_FUN_00820F70.cpp
// FUNCTION: 0x00820F70
void NxBoxControllerDesc::vfunction2()
{
    unk2C = 0.7070000171661377f;
    unk08 = 0;
    unk30 = 0.10000000149011612f;
    unk28 = 1;
    unk38 = 0;
    unk40 = 0;
    unk34 = 0.5f;
    unk3C = 0;
    unk20 = 0.0;
    unk18 = 0.0;
    unk10 = 0.0;
    unk48 = 0.5f;
    unk4C = 1.0f;
    unk50 = 0.5f;
}

// From src/ThirdParty_PhysX/0x008221F0_FUN_008221F0.cpp
// FUNCTION: 0x008221F0
NxUserRaycastReport *NxUserRaycastReport::DeletingDestructor(unsigned char flags)
{
    this->NxUserRaycastReport::~NxUserRaycastReport();
    if (flags & 1)
    {
        operator delete(this);
    }
    return this;
}
