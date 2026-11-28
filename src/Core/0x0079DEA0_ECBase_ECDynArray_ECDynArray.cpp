struct CCVisualEffect;
namespace std
{
template <class K, class V> struct pair
{
    K first;
    V second;
    pair()
    {
    }
};
template <class T> struct vector
{
    int unk0;
    T *first;
    T *last;
    T *end;
    vector() : first(0), last(0), end(0)
    {
    }
    ~vector();
    void resize(unsigned int n, T v);
};
} // namespace std
namespace ECBase
{
template <class T> class ECDynArray : public std::vector<T>
{
  public:
    ECDynArray(unsigned int n);
};
} // namespace ECBase
// FUNCTION: 0x0079DEA0
template <> ECBase::ECDynArray<std::pair<unsigned int, CCVisualEffect *> >::ECDynArray(unsigned int n)
{
    if (n > 0)
        resize(n, std::pair<unsigned int, CCVisualEffect *>());
}
