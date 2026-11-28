extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std
{
template <class T> struct vector
{
    void push_back(const T &value);
};
} // namespace std

namespace ECBase
{
template <class T> struct ECDynArray
{
    int pad0;
    T *first;
    T *last;
    T *end;
    static T s_default;

    unsigned int size() const
    {
        return first == 0 ? 0 : (unsigned int)(last - first);
    }
    T &operator[](unsigned int i)
    {
        if (!(i < size()))
            _invalid_parameter_noinfo();
        return first[i];
    }
    T *AtPtr(unsigned int i)
    {
        if (i < size())
            return &(*this)[i];
        return &s_default;
    }
};
} // namespace ECBase

class CGameEffect;

class EffectMatcherVector
{
  public:
    bool MatchesAll(CGameEffect *effect);
};

class EffectList
{
  public:
    void CollectEffectsMatchingPattern(std::vector<CGameEffect *> *outEffects, EffectMatcherVector *pattern);

    CGameEffect *topAnimationEffect;
    ECBase::ECDynArray<CGameEffect *> effects;
};

// FUNCTION: 0x00A64A80
void EffectList::CollectEffectsMatchingPattern(std::vector<CGameEffect *> *outEffects, EffectMatcherVector *pattern)
{
    for (unsigned int i = 0; i < effects.size(); ++i)
    {
        CGameEffect **elem = effects.AtPtr(i);
        if (*elem != 0)
        {
            if (pattern->MatchesAll(*elem))
            {
                outEffects->push_back(*effects.AtPtr(i));
            }
        }
    }
}
