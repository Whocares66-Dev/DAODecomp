void __cdecl _invalid_parameter_noinfo();
namespace std
{
class wstring
{
    int pad[7];
};
template <class T> class vector;
template <class T> struct VecIter
{
    vector<T> *cont;
    T *ptr;
    __forceinline VecIter operator+(int n) const
    {
        VecIter r = *this;
        r.ptr += n;
        if (r.ptr > cont->last || r.ptr < cont->first)
            _invalid_parameter_noinfo();
        return r;
    }
};
template <class T> class vector
{
  public:
    void *unk0;
    T *first;
    T *last;
    VecIter<T> erase(VecIter<T>, VecIter<T>);
    __forceinline void discardErase(VecIter<T> a, VecIter<T> b)
    {
        erase(a, b);
    }
    __forceinline VecIter<T> begin()
    {
        VecIter<T> r = {this, first};
        if (first > last)
            _invalid_parameter_noinfo();
        return r;
    }
    __forceinline VecIter<T> end()
    {
        VecIter<T> r = {this, last};
        if (first > last)
            _invalid_parameter_noinfo();
        return r;
    }
};
} // namespace std
class GuiFSCommand
{
  public:
    template <class T> void EraseVectorRange(unsigned index, int count);
};
// FUNCTION: 0x0051F910
template <class T> void GuiFSCommand::EraseVectorRange(unsigned index, int count)
{
    std::vector<T> &v = *(std::vector<T> *)this;
    if (v.first && index < (unsigned)(v.last - v.first))
    {
        if (index + count >= (unsigned)(v.last - v.first))
            v.discardErase(v.begin() + index, v.end());
        else
            v.discardErase(v.begin() + index, v.begin() + index + count);
    }
}
template void GuiFSCommand::EraseVectorRange<std::wstring>(unsigned, int);
