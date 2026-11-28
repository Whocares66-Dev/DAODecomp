extern "C" void __cdecl _invalid_parameter_noinfo();

namespace GUI
{
class ChampionshipSub
{
  public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21(int v);
    int pad[3];
};

class ChampionshipScoreboardEntry
{
  public:
    int pad0[0x58 / 4];
    ChampionshipSub sub58;
    int pad1[(0x80 - 0x58 - sizeof(ChampionshipSub)) / 4];
    ChampionshipSub sub80;
    ChampionshipSub sub90;
};
} // namespace GUI

namespace ECBase
{
template <class T> class ECDynArray
{
  public:
    virtual void vf00();
    T *begin;
    T *end;
    static T s_default;
    unsigned int size() const
    {
        return begin == 0 ? 0 : (unsigned int)(end - begin);
    }
    T &operator[](unsigned int n)
    {
        if (!(n < size()))
            _invalid_parameter_noinfo();
        return *(begin + n);
    }
    __forceinline T *Ptr(unsigned int index)
    {
        if (index < size())
            return &(*this)[index];
        return &s_default;
    }
};
} // namespace ECBase

class Stub
{
  public:
    ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *> *GetAddress_0xC();
};

namespace GUI
{
class GUIChampionshipScoreboard
{
  public:
    int pad0[0xc0 / 4];
    void ForScript_SetChampionshipScoreboardEntry(unsigned int index, int a, int b, int c);
};

} // namespace GUI
// FUNCTION: 0x0072C210
void GUI::GUIChampionshipScoreboard::ForScript_SetChampionshipScoreboardEntry(unsigned int index, int a, int b, int c)
{
    if (index < 0x1f)
    {
        ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *> *arr =
            reinterpret_cast<Stub *>(reinterpret_cast<char *>(this) + 0xc0)->GetAddress_0xC();
        (*arr->Ptr(index))->sub58.vf21(a);
        (*arr->Ptr(index))->sub80.vf21(b);
        (*arr->Ptr(index))->sub90.vf21(c);
    }
}
