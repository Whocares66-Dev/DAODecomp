#include <new>
namespace OC3Ent {
namespace Face {
void *__cdecl FxAlloc(unsigned);
class FxAnimCurve {
public:
  int pad[8];
  FxAnimCurve(const FxAnimCurve *);
};
template <class T> struct FxArrayBase {
  T *data;
  unsigned capacity, size;
  __forceinline FxArrayBase(unsigned n) {
    T *p;
    if (n == 0)
      p = 0;
    else
      p = (T *)FxAlloc(n * sizeof(T));
    data = p;
    capacity = n;
    size = 0;
  }
  ~FxArrayBase();
};
template <class T> class FxArray : public FxArrayBase<T> {
public:
  FxArray(const FxArray &other);
};
template <class T> __forceinline void construct(T *dest, const T *src) {
  new (dest) T(src);
}
// Copies an array of animation curves.
// FUNCTION: 0x00A0C9E0
template <>
FxArray<FxAnimCurve>::FxArray(const FxArray &other)
    : FxArrayBase<FxAnimCurve>(other.size) {
  while (size < other.size) {
    construct(data + size, other.data + size);
    ++size;
  }
}
} // namespace Face
} // namespace OC3Ent
