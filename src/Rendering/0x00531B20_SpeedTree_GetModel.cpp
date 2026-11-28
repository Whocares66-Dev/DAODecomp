extern "C" void __cdecl _invalid_parameter_noinfo();
extern void *DAT_00C3185C;
namespace ECBase
{
template <class T> class ECDynArray
{
  public:
    int unk0;
    T *first;
    T *last;
    T *capacity;
    __forceinline unsigned Size() const
    {
        return first == 0 ? 0 : last - first;
    }
    __forceinline T &operator[](unsigned i)
    {
        if (!(i < Size()))
            _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline T &At(unsigned i)
    {
        if (i < Size())
            return (*this)[i];
        return DAT_00C3185C;
    }
};
} // namespace ECBase
class SpeedTree
{
  public:
    void *GetModel(unsigned index);
    int pad0[0x1f4 / 4];
    ECBase::ECDynArray<void *> models;
};
// FUNCTION: 0x00531B20
void *SpeedTree::GetModel(unsigned index)
{
    if (index >= models.Size())
        return 0;
    return models.At(index);
}
