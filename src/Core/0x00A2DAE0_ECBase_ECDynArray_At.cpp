struct PRCDownloadingContent;

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase
{
template <class T> class ECDynArray
{
  public:
    int pad0;
    T *begin;
    T *end;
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
    void *At(unsigned int index);
    static ECDynArray<PRCDownloadingContent *> s_default2;
};
} // namespace ECBase

// FUNCTION: 0x00A2DAE0
template <class T> void *ECBase::ECDynArray<T>::At(unsigned int index)
{
    if (index < size())
    {
        return &(*this)[index];
    }
    return &ECDynArray<PRCDownloadingContent *>::s_default2;
}

template void *ECBase::ECDynArray<PRCDownloadingContent *>::At(unsigned int);
