namespace std
{
template <class A, class B> struct pair
{
    A first;
    B second;
};
struct Elem8
{
    unsigned int lo;
    unsigned int hi;
};
template <class T> class vector
{
  public:
    void resize(unsigned int n, T val);
};
} // namespace std

struct Guard
{
    Guard()
    {
    }
    ~Guard();
};

namespace ECBase
{
template <class T> class ECDynArray
{
  public:
    ECDynArray(unsigned int count);
    int pad0;
    int unk4;
    int unk8;
    int unkC;
    Guard guard;
};
} // namespace ECBase

class Stub
{
  public:
    unsigned int *Reset_Id_0x00_Float_0x04();
    unsigned int buf[2];
};

unsigned int *Stub::Reset_Id_0x00_Float_0x04()
{
    buf[0] = 0;
    buf[1] = 0;
    return buf;
}

// FUNCTION: 0x00618790
template <>
ECBase::ECDynArray<std::pair<unsigned int, float> >::ECDynArray(unsigned int count) : unk4(0), unk8(0), unkC(0)
{
    if (count > 0)
    {
        Stub tmp;
        std::Elem8 *p = (std::Elem8 *)tmp.Reset_Id_0x00_Float_0x04();
        ((std::vector<std::Elem8> *)this)->resize(count, *p);
    }
}
