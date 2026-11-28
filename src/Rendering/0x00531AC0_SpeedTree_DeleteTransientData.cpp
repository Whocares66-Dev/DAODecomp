extern "C" void __cdecl _invalid_parameter_noinfo();
class CSpeedTreeRT
{
  public:
    void DeleteTransientData();
};
extern CSpeedTreeRT *DAT_00C3185C;
namespace ECBase
{
template <class T> struct ECDynArray
{
    int unk0;
    T *first;
    T *last;
    T *end;
    __forceinline unsigned Count() const
    {
        return first == 0 ? 0 : unsigned(last - first);
    }
    __forceinline T &operator[](unsigned i)
    {
        if (!(i < Count()))
            _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline T &At(unsigned i)
    {
        if (i < Count())
            return (*this)[i];
        return DAT_00C3185C;
    }
};
} // namespace ECBase
class SpeedTree
{
  public:
    static void __stdcall DeleteTransientData(ECBase::ECDynArray<CSpeedTreeRT *> &trees);
};
// FUNCTION: 0x00531AC0
void __stdcall SpeedTree::DeleteTransientData(ECBase::ECDynArray<CSpeedTreeRT *> &trees)
{
    const unsigned count = trees.Count();
    for (unsigned i = 0; i < count; ++i)
        trees.At(i)->DeleteTransientData();
}
