
namespace Fesl
{
class FeslDateData
{
  public:
    FeslDateData()
    {
        unk4 = 1;
        unk5 = 1;
        unk8 = 0;
        unk6 = 0x7b2;
    }
    unsigned char unk4, unk5;
    unsigned short unk6;
    unsigned char unk8, unk9, unkA;
};
class FeslDateTime : public FeslDateData
{
  public:
    FeslDateTime();
    virtual ~FeslDateTime();
};
} // namespace Fesl
// Initializes the date and time to their default values.

struct FeslValue
{
    int unk0;
    signed char unk4, unk5;
    short unk6;
    signed char unk8, unk9, unkA;
    bool FUN_0041DC70(const FeslValue &other) const;
};
// Compares fields in order.

struct Packet
{
    char pad0[4];
    unsigned char field4;
    unsigned char field5;
    unsigned short field6;
    unsigned char field8;
    unsigned char field9;
    unsigned char fieldA;
    unsigned char Equals(const Packet &other) const;
};

// From src/ThirdParty_Fesl/0x0041D9C0_FUN_0041D9C0.cpp
// FUNCTION: 0x0041D9C0
Fesl::FeslDateTime::FeslDateTime()
{
    unk8 = 0;
    unk9 = 0;
    unkA = 0;
}

// From src/ThirdParty_Fesl/0x0041DC70_FUN_0041DC70.cpp
// FUNCTION: 0x0041DC70
bool FeslValue::FUN_0041DC70(const FeslValue &other) const
{
    if (unk6 < other.unk6)
        return true;
    if (unk6 == other.unk6)
    {
        if (unk4 < other.unk4)
            return true;
        if (unk4 == other.unk4)
        {
            if (unk5 < other.unk5)
                return true;
            if (unk5 == other.unk5)
            {
                if (unk8 < other.unk8)
                    return true;
                if (unk8 == other.unk8)
                {
                    if (unk9 < other.unk9)
                        return true;
                    if (unk9 == other.unk9)
                        return unkA < other.unkA;
                }
            }
        }
    }
    return false;
}

// From src/ThirdParty_Fesl/0x0041DCE0_FUN_0041DCE0.cpp
// FUNCTION: 0x0041DCE0
unsigned char Packet::Equals(const Packet &other) const
{
    return field6 == other.field6 && field4 == other.field4 && field5 == other.field5 && field8 == other.field8 &&
           field9 == other.field9 && fieldA == other.fieldA;
}
