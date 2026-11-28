struct FUN_0043CB30_Obj
{
    int data[34];
    FUN_0043CB30_Obj *FUN_0043CB30(const FUN_0043CB30_Obj &other);
};
namespace std
{
template <class T> class vector
{
  public:
    T *first;
    T *last;
    T *end;
    void FUN_0043FEE0(T *, const T &);
    T *FUN_004406F0(T *, const T &);
};
} // namespace std
// Inserts an object and returns its position after possible reallocation.
// FUNCTION: 0x004406F0
template <class T> T *std::vector<T>::FUN_004406F0(T *pos, const T &value)
{
    int index = pos - first;
    if (last != end && pos == last)
    {
        T *p = last++;
        if (p)
            p->FUN_0043CB30(value);
    }
    else
    {
        FUN_0043FEE0(pos, value);
    }
    return first + index;
}
template FUN_0043CB30_Obj *std::vector<FUN_0043CB30_Obj>::FUN_004406F0(FUN_0043CB30_Obj *, const FUN_0043CB30_Obj &);
