namespace std
{
class wstring
{
  public:
    int pad[7];
    wstring(const wchar_t *s);
    ~wstring();
};
template <class T> class vector
{
  public:
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    vector()
    {
        unk4 = 0;
        unk8 = 0;
        unkC = 0;
    }
    void *operator=(void *other);
    ~vector();
};
} // namespace std

namespace ECBase
{
template <class T> class ECDynArray : public std::vector<T>
{
  public:
    ECDynArray(const ECDynArray &other);
};
} // namespace ECBase

// FUNCTION: 0x0053B060
template <> ECBase::ECDynArray<std::wstring>::ECDynArray(const ECBase::ECDynArray<std::wstring> &other)
{
    std::vector<std::wstring>::operator=(const_cast<ECDynArray *>(&other));
}
