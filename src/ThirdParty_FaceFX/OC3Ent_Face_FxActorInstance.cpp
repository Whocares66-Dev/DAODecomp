
// From src/ThirdParty_FaceFX/0x00A0B990_OC3Ent_Face_FxActorInstance_StopAnim.cpp
namespace OC3Ent
{
namespace Face
{
    class FxName
    {
    public:
        int value;
        FxName& operator=(const FxName&);
        static const FxName NullName;
    };
    class FxActorInstance
    {
    public:
        int pad0[4];
        FxName name10;
        FxName name14;
        int unk18;
        double unk20;
        float unk28;
        float unk2C;
        unsigned char unk30;
        unsigned char unk31;
        int unk34;
        void StopAnim();
    };
}
}
extern double DAT_00B57318;
extern float DAT_00B57300;

// FUNCTION: 0x00A0B990
void OC3Ent::Face::FxActorInstance::StopAnim()
{
    name10 = OC3Ent::Face::FxName::NullName;
    name14 = OC3Ent::Face::FxName::NullName;
    unk20 = -2147483648.0;
    unk28 = -2147483648.0f;
    unk18 = 0;
    unk30 = 0;
    unk2C = -2147483648.0f;
    unk31 = 0;
    unk34 = 2;
}

// From src/ThirdParty_FaceFX/0x00A0C5C0_OC3Ent_Face_FxActorInstance_scalardeletingdestructor.cpp
// best attempt, score 4 (0 = match), matched before an upstream rename: only names need updating
namespace OC3Ent
{
namespace Face
{
    class FxActor
    {
    public:
        ~FxActor();
        FxActor* vfunction3(unsigned char flags);
    };
    void FxFree(void* p, int size);
}
}

// FUNCTION: 0x00A0C5C0
OC3Ent::Face::FxActor* OC3Ent::Face::FxActor::vfunction3(unsigned char flags)
{
    this->~FxActor();
    if ((flags & 1) != 0)
        OC3Ent::Face::FxFree(this, 0x48);
    return this;
}
