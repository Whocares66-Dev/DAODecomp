// Candidate for 0x005E3980 CClientOptions::BuildRefreshRateChoices.
namespace Eclipse
{
// Leftover private view: this file still carries its own stand-ins for
// std/ECBase, so it cannot take the real header.
class IGraphicsInternal
{
  public:
    virtual void s00();
    virtual void s01();
    virtual void s02();
    virtual void s03();
    virtual void s04();
    virtual void s05();
    virtual void s06();
    virtual void s07();
    virtual void s08();
    virtual void s09();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void *GetDisplayEnumerator();
};
} // namespace Eclipse

namespace SmartData
{
template <class T> class Attribute
{
  public:
    int Get();
    int unk0[4];
};
} // namespace SmartData

struct Pair
{
    int a;
    int b;
};

struct Ent12
{
    unsigned a;
    unsigned b;
    unsigned c;
};

void __cdecl _invalid_parameter_noinfo();

namespace std
{
template <class T> struct less
{
};

template <class T> struct vector
{
    int unk0;
    T *first;
    T *last;
    T *end;
    unsigned size();
    void push_back(const T &v);
    __forceinline unsigned count() const
    {
        return first == 0 ? 0 : (unsigned)(last - first);
    }
    __forceinline T &unchecked(unsigned i)
    {
        if (!(i < count()))
            _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline T &at(unsigned i, T &fallback)
    {
        if (i < count())
            return unchecked(i);
        return fallback;
    }
};

template <class A, class B, class C> void _Sort(A first, A last, B ideal, C pred);
} // namespace std

extern int DAT_00c32ab4;
extern int DAT_00c32aa8;
namespace ECBase
{
template <class T> struct ECDynArray
{
    static T s_default;
};
} // namespace ECBase

__forceinline unsigned IntSize(std::vector<unsigned> *v)
{
    unsigned *f = v->first;
    return f == 0 ? 0 : (unsigned)(v->last - f);
}

class Core
{
  public:
    void VectorClear(char c);
    template <class T> int VectorIndexOf(T *value);
};

extern Eclipse::IGraphicsInternal *g_graphics;

void __cdecl _invalid_parameter_noinfo();

class CClientOptions
{
  public:
    char pad0[0x440];
    SmartData::Attribute<int> refreshRate; // 0x440
    char pad1[0x894 - 0x450];
    std::vector<Pair> resolutions; // 0x894
    char pad2[0x8c0 - 0x8a4];
    SmartData::Attribute<int> unk8C0;           // 0x8c0
    std::vector<unsigned int> choices;          // 0x8d0
    SmartData::Attribute<int> refreshRateIndex; // 0x8e0

    void BuildRefreshRateChoices();
};

// FUNCTION: 0x005E3980
void CClientOptions::BuildRefreshRateChoices()
{
    unsigned rate;
    SmartData::Attribute<int> *indexAttribute = &refreshRateIndex;
    CClientOptions *options = this;
    ((void(__thiscall *)(void *, int))(*(void ***)indexAttribute)[21])(indexAttribute, 0);

    Pair *chosen;
    unsigned sel = (unsigned)unk8C0.Get();
    chosen = &resolutions.at(sel, *(Pair *)&DAT_00c32ab4);

    void *r = g_graphics->GetDisplayEnumerator();
    std::vector<Ent12> *list = (std::vector<Ent12> *)((void *(__thiscall *)(void *))(*(void ***)r)[3])(r);

    std::vector<unsigned int> *out = &choices;
    ((Core *)out)->VectorClear(0);

    unsigned i = 0;
    if (list->size() > 0)
    {
        do
        {
            Ent12 *e;
            e = &list->at(i, *(Ent12 *)&DAT_00c32aa8);
            if (e->a == (unsigned)chosen->a)
            {
                Ent12 *e2 = &list->at(i, *(Ent12 *)&DAT_00c32aa8);
                if (e2->b == (unsigned)chosen->b)
                {
                    Ent12 *e3 = &list->at(i, *(Ent12 *)&DAT_00c32aa8);
                    rate = e3->c;
                    int idx = ((Core *)out)->VectorIndexOf<unsigned int>(&rate);
                    if (idx == -1)
                    {
                        out->push_back(rate);
                    }
                }
            }
            i = i + 1;
        } while (i < list->size());
    }

    unsigned *last = out->last;
    if (out->first > last)
    {
        _invalid_parameter_noinfo();
    }
    unsigned *first = out->first;
    if (first > out->last)
    {
        _invalid_parameter_noinfo();
    }
    std::less<int> pred;
    std::_Sort<int *, int, std::less<int> >((int *)first, (int *)last, ((char *)last - (char *)first) >> 2, pred);

    for (unsigned j = 0; j < IntSize(&options->choices); ++j)
    {
        int *p = (int *)&out->at(j, *(unsigned *)&ECBase::ECDynArray<int>::s_default);
        if (*p == options->refreshRate.Get())
        {
            ((void(__thiscall *)(void *, int))(*(void ***)indexAttribute)[21])(indexAttribute, (int)j);
            break;
        }
    }
}
