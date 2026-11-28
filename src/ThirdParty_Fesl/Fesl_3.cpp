
namespace Fesl
{
class FeslDate
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    unsigned char unk4;
    unsigned char unk5;
    unsigned short unk6;
    int FUN_0041D510(int day);
    __forceinline int SetMonth(int month)
    {
        if (month - 1U <= 11)
        {
            unk4 = month;
            return 0;
        }
        return -2;
    }
    __forceinline int SetYear(short year)
    {
        if (year >= 1900)
        {
            unk6 = year;
            return 0;
        }
        return -4;
    }
    int SetDate(int month, int day, short year);
};
} // namespace Fesl

namespace Fesl
{
class FeslDateTime
{
  public:
    FeslDateTime();
    ~FeslDateTime();
    FeslDateTime &operator=(const FeslDateTime &rhs);

  private:
    unsigned char unk0[4];
    unsigned char f4;
    unsigned char f5;
    unsigned short f6;
    unsigned char f8;
    unsigned char f9;
    unsigned char fa;
};
} // namespace Fesl

// From src/ThirdParty_Fesl/0x0041DC30_Fesl_FeslDateTime_operator.cpp
// FUNCTION: 0x0041DC30
namespace Fesl
{
FeslDateTime &FeslDateTime::operator=(const FeslDateTime &rhs)
{
    this->f4 = rhs.f4;
    this->f5 = rhs.f5;
    this->f6 = rhs.f6;
    this->f8 = rhs.f8;
    this->f9 = rhs.f9;
    this->fa = rhs.fa;
    return *this;
}
} // namespace Fesl
