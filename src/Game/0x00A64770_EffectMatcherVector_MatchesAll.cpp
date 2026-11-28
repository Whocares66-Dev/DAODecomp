class CGameEffect;
extern "C" void __cdecl _invalid_parameter_noinfo();
struct EffectMatcherEntry
{
    void *testFunction;
    int value;
    bool flag;
};

extern EffectMatcherEntry DAT_00C4C534;

namespace std
{
template <class T> class vector
{
  public:
    unsigned int size();
    int pad0;
    T *first;
    T *last;
    __forceinline unsigned count() const
    {
        return first == 0 ? 0 : last - first;
    }
    __forceinline T &operator[](unsigned i)
    {
        if (!(i < count()))
            _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline T &at(unsigned i)
    {
        if (i < count())
            return (*this)[i];
        return DAT_00C4C534;
    }
};
} // namespace std

class EffectMatcherVector : public std::vector<EffectMatcherEntry>
{
  public:
    bool MatchesAll(CGameEffect *effect);
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
};

// FUNCTION: 0x00A64770
bool EffectMatcherVector::MatchesAll(CGameEffect *effect)
{
    unsigned int i = 0;
    for (; i < size(); ++i)
    {
        void *fn = at(i).testFunction;
        EffectMatcherEntry e = at(i);
        bool r = ((bool(__thiscall *)(EffectMatcherVector *, CGameEffect *, int))fn)(this, effect, e.value);
        if (r == e.flag)
        {
            return false;
        }
    }
    return true;
}
