namespace std
{
template <class A, class B> struct pair
{
    A first;
    B second;
};
} // namespace std
void __cdecl _invalid_parameter_noinfo();
namespace std
{
template <class T> class vector
{
  public:
    int pad0;
    T *first;
    T *last;
    struct iterator
    {
        vector *container;
        T *ptr;
        __forceinline iterator operator+(unsigned int n) const
        {
            iterator r = *this;
            T *np = r.ptr + n;
            if (np > r.container->last || np < r.container->first)
                _invalid_parameter_noinfo();
            r.ptr = np;
            return r;
        }
    };
    __forceinline iterator begin()
    {
        T *p = first;
        if (p > last)
            _invalid_parameter_noinfo();
        iterator r = {this, p};
        return r;
    }
    __forceinline iterator end()
    {
        T *p = last;
        if (first > p)
            _invalid_parameter_noinfo();
        iterator r = {this, p};
        return r;
    }
    iterator erase(iterator, iterator);
    __forceinline void remove(iterator a, iterator b)
    {
        erase(a, b);
    }
};
} // namespace std
namespace ECBase
{
template <class T> class ECDynArray : public std::vector<T>
{
  public:
    void RemoveRange(unsigned int index, unsigned int count);
};
} // namespace ECBase
// FUNCTION: 0x00617B30
template <>
void ECBase::ECDynArray<std::pair<unsigned int, float> >::RemoveRange(unsigned int index, unsigned int count)
{
    if (first)
    {
        unsigned int n = last - first;
        if (index < n)
        {
            if (index + count >= n)
                remove(begin() + index, end());
            else
                remove(begin() + index, begin() + index + count);
        }
    }
}
