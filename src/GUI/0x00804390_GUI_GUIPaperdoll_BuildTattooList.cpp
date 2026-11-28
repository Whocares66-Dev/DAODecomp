#include "ECBase/ECString.h"
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std
{

template <class T> class vector
{
  public:
    int pad;
    T *first;
    T *last;
    T *end;
    void resize(unsigned);
    void push_back(const T &);
    unsigned size() const
    {
        return first ? last - first : 0;
    }
};
} // namespace std
class CCCreatureStats
{
  public:
    int GetBackground();
};
namespace SmartData
{
class Attribute
{
  public:
    CCCreatureStats *Get();
};
} // namespace SmartData
class CCCreature
{
  public:
    int GetRacialType();
    char pad[0x7c4];
    SmartData::Attribute stats;
};
namespace ECBase
{
typedef ECBase::ECString ECString;
template <class T> class ECDynArray
{
  public:
    int pad;
    T *first;
    T *last;
    T *end;
    static T s_default;
    unsigned size() const
    {
        return first ? last - first : 0;
    }
    T &operator[](unsigned i)
    {
        return i < size() ? first[i] : s_default;
    }
};
} // namespace ECBase
namespace GUI
{
class CharGenMorphConfig
{
  public:
    char pad[0x220];
    int unk220;
    ECBase::ECString *first;
    ECBase::ECString *last;
    int end;
    static CharGenMorphConfig *Get();
    unsigned size() const
    {
        if (!first)
            return 0;
        return last - first;
    }
    ECBase::ECString &at(unsigned i)
    {
        if (i < size())
        {
            if (!(i < size()))
                _invalid_parameter_noinfo();
            return first[i];
        }
        return ECBase::ECDynArray<ECBase::ECString>::s_default;
    }
};
class GUIPaperdoll
{
  public:
    struct TattooEntry
    {
        ECBase::ECString name;
        int component;
        __forceinline TattooEntry(const wchar_t *s, int n) : name(s), component(n)
        {
        }
    };
    char pad[0x58];
    CCCreature *creature58;
    void BuildTattooList(std::vector<TattooEntry> *list);
};
} // namespace GUI
GUI::GUIPaperdoll::TattooEntry __cdecl FUN_007FEC70(ECBase::ECString name, int component);
// FUNCTION: 0x00804390
void GUI::GUIPaperdoll::BuildTattooList(std::vector<TattooEntry> *list)
{
    list->resize(0);
    list->push_back(TattooEntry(L"", 0));
    if (creature58)
    {
        int background = creature58->stats.Get()->GetBackground();
        int race = creature58->GetRacialType();
        if (race == 3 || (race == 2 && background != 1))
        {
            list->push_back(TattooEntry(L"UH_PCT_H01_0T", 0));
            list->push_back(TattooEntry(L"UH_PCT_H01_0T", 1));
            list->push_back(TattooEntry(L"UH_PCT_H01_0T", 2));
            list->push_back(TattooEntry(L"UH_PCT_H01_0T", 3));
            list->push_back(TattooEntry(L"UH_PCT_H02_0T", 0));
            list->push_back(TattooEntry(L"UH_PCT_H02_0T", 1));
            list->push_back(TattooEntry(L"UH_PCT_H02_0T", 2));
            list->push_back(TattooEntry(L"UH_PCT_H02_0T", 3));
        }
        if (race == 2 && (background == 1 || background == 6))
        {
            list->push_back(TattooEntry(L"UH_TAT_ED1_0T", 2));
            list->push_back(TattooEntry(L"UH_TAT_ED1_0T", 3));
            list->push_back(TattooEntry(L"UH_TAT_ED1_0T", 0));
            list->push_back(TattooEntry(L"UH_TAT_ED1_0T", 1));
            list->push_back(TattooEntry(L"UH_TAT_ED2_0T", 0));
            list->push_back(TattooEntry(L"UH_TAT_ED2_0T", 1));
            list->push_back(TattooEntry(L"UH_TAT_ED2_0T", 2));
            list->push_back(TattooEntry(L"UH_TAT_ED2_0T", 3));
            list->push_back(TattooEntry(L"UH_TAT_ED3_0T", 0));
            list->push_back(TattooEntry(L"UH_TAT_ED3_0T", 1));
            list->push_back(TattooEntry(L"UH_TAT_ED3_0T", 2));
            list->push_back(TattooEntry(L"UH_TAT_ED3_0T", 3));
            list->push_back(TattooEntry(L"UH_TAT_ED4_0T", 0));
            list->push_back(TattooEntry(L"UH_TAT_ED4_0T", 1));
            list->push_back(TattooEntry(L"UH_TAT_ED4_0T", 2));
            list->push_back(TattooEntry(L"UH_TAT_ED4_0T", 3));
        }
        if (race == 1)
        {
            if (background == 5 || background == 6)
            {
                list->push_back(TattooEntry(L"UH_PCT_DN1_0T", 0));
                list->push_back(TattooEntry(L"UH_PCT_DN1_0T", 1));
                list->push_back(TattooEntry(L"UH_PCT_DN1_0T", 2));
                list->push_back(TattooEntry(L"UH_PCT_DN1_0T", 3));
            }
            if (background == 2 || background == 6)
            {
                list->push_back(TattooEntry(L"UH_PMT_001_0T", 3));
                list->push_back(TattooEntry(L"UH_PCT_DC1_0T", 0));
                list->push_back(TattooEntry(L"UH_PCT_DC1_0T", 1));
                list->push_back(TattooEntry(L"UH_PCT_DC1_0T", 2));
                list->push_back(TattooEntry(L"UH_PCT_DC1_0T", 3));
            }
        }
    }
    if (list->size() == 1)
    {
        for (unsigned i = 0; i < CharGenMorphConfig::Get()->size(); ++i)
        {
            for (unsigned j = 0; j < 4; ++j)
                list->push_back(FUN_007FEC70(CharGenMorphConfig::Get()->at(i), j));
        }
    }
}
