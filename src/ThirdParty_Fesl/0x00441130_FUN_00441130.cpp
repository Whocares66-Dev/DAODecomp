struct Range;
struct FeslBuffer {
  int data[25];
};
struct Pair {
  FeslBuffer *first;
  bool second;
};
bool FUN_00438210(const Range *, const Range *);
struct FUN_004410D0_Obj {
  Pair FUN_004410D0(const char **);
};
namespace std {
template <class T> class vector {
public:
  T *first;
  T *last;
  T *end;
  T *FUN_00440FA0(T *, const char **);
  T *FUN_00441130(T *, const char **);
};
} // namespace std
// Inserts at the hint when ordered, otherwise finds the insertion position.
// FUNCTION: 0x00441130
template <class T> T *std::vector<T>::FUN_00441130(T *pos, const char **value) {
  if ((pos != last &&
       !FUN_00438210((const Range *)value, (const Range *)pos)) ||
      (pos != first &&
       !FUN_00438210((const Range *)(pos - 1), (const Range *)value))) {
    Pair r = ((FUN_004410D0_Obj *)this)->FUN_004410D0(value);
    return r.first;
  }
  return FUN_00440FA0(pos, value);
}
template FeslBuffer *std::vector<FeslBuffer>::FUN_00441130(FeslBuffer *,
                                                           const char **);
