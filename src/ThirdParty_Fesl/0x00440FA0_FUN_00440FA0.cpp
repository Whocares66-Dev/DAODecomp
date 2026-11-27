struct FeslBuffer {
  int data[25];
  FeslBuffer *FUN_00440910(const char **data);
};
namespace std {
template <class T> class vector {
public:
  T *first;
  T *last;
  T *end;
  void FUN_00440E60(T *, const char **);
  T *FUN_00440FA0(T *, const char **);
};
} // namespace std
// Inserts a buffer and returns its position after possible reallocation.
// FUNCTION: 0x00440FA0
template <class T> T *std::vector<T>::FUN_00440FA0(T *pos, const char **value) {
  int index = pos - first;
  if (last != end && pos == last) {
    T *p = last++;
    if (p)
      p->FUN_00440910(value);
  } else {
    FUN_00440E60(pos, value);
  }
  return first + index;
}
template FeslBuffer *std::vector<FeslBuffer>::FUN_00440FA0(FeslBuffer *,
                                                           const char **);
