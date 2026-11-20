namespace OC3Ent { namespace Face {
class FxName {
public:
    const char* GetAsString();
    static int NullName;
    int unk0;
    int unk4;
};
}}

// FUNCTION: 0x00A08BE0
const char* OC3Ent::Face::FxName::GetAsString()
{
    if (unk0 == 0)
        unk0 = NullName;
    return *(const char**)unk0 + 8;
}
