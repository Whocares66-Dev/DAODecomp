#include <vector>
// Isolate the legacy string declaration from the standard library's typedef.
#define wstring Gff4HeaderWstring
#include "Gff4/StructReader.h"
#undef wstring
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
 void _Tidy(bool eraseAll);
};
template<class T> void ECDynArray<T>::_Tidy(bool eraseAll) {
 if (eraseAll) { clear(); std::vector<T>().swap(*this); }
 else if (!empty()) {
  T value;
  value.image = 0;
  value.imageSize = 0;
  value.dataPtr = 0;
  resize(0,value);
 }
}
}
// FUNCTION: 0x004EC6B0 ECBase::ECDynArray<Gff4::StructReader>::_Tidy
template void ECBase::ECDynArray<Gff4::StructReader>::_Tidy(bool);
