namespace OC3Ent { namespace Face {
class FxName {
public:
    int value;
    FxName& operator=(const FxName&);
    static const FxName NullName;
};
class FxActorInstance {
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
}}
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

