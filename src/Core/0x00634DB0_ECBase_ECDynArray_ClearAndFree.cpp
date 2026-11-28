namespace std
{
template <class T> class vector
{
  public:
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector()
    {
        _Tidy();
    }
    int pad[4];
};
} // namespace std

namespace ECBase
{
template <class T> class ECDynArray
{
  public:
    void *operator=(void *other);
    static void ClearAndFree(int unused, ECDynArray *self);
    int pad0;
    int unk4;
    int unk8;
};
} // namespace ECBase

// FUNCTION: 0x00634DB0
template <> void ECBase::ECDynArray<unsigned int>::ClearAndFree(int unused, ECDynArray<unsigned int> *self)
{
    self->operator=(&std::vector<void *>(0));
}
