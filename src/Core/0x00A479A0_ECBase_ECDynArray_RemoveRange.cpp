void __cdecl _invalid_parameter_noinfo();

namespace std
{
template <class T> class vector
{
  public:
    template <class It> It erase(It a, It b);
};
} // namespace std

namespace ECBase
{
struct Elem12
{
    int d[3];
};

template <class T> class ECDynArray : public std::vector<T>
{
  public:
    struct Iter
    {
        ECDynArray *c;
        T *p;
        __forceinline Iter operator+(unsigned int n) const
        {
            Iter r = *this;
            T *np = p + n;
            if (!(np <= c->last && np >= c->first))
                _invalid_parameter_noinfo();
            r.p = np;
            return r;
        }
    };
    __forceinline Iter begin()
    {
        T *f = first;
        if (f > last)
            _invalid_parameter_noinfo();
        Iter r;
        r.c = this;
        r.p = f;
        return r;
    }
    __forceinline Iter end()
    {
        T *l = last;
        if (first > l)
            _invalid_parameter_noinfo();
        Iter r;
        r.c = this;
        r.p = l;
        return r;
    }
    unsigned int size() const
    {
        return first == 0 ? 0 : (unsigned int)(last - first);
    }
    __forceinline void erase_range(Iter a, Iter b)
    {
        erase(a, b);
    }
    void RemoveRange(unsigned int index, unsigned int count);
    int unk0;
    T *first;
    T *last;
};
} // namespace ECBase

// FUNCTION: 0x00A479A0
template <> void ECBase::ECDynArray<ECBase::Elem12>::RemoveRange(unsigned int index, unsigned int count)
{
    if (first != 0)
    {
        unsigned int n = size();
        if (index < n)
        {
            if (index + count >= n)
            {
                erase_range(begin() + index, end());
            }
            else
            {
                erase_range(begin() + index, (begin() + index) + count);
            }
        }
    }
}
