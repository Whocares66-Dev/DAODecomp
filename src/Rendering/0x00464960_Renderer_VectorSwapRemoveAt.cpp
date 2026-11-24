#include <vector>
namespace Renderer { class ObjectNodeLightReference; }
#include "General/SafePointer.h"
namespace Renderer {
template<class T> void __fastcall VectorSwapRemoveAt(std::vector<T>* vec, void*, unsigned int index) {
 std::vector<T>& v = *vec;
 if (index < v.size()) {
  *(v.begin() + index) = *(v.end() - 1);
  unsigned int n = v.size();
  v.resize(n-1, T(0));
 }
}
}
// FUNCTION: 0x00464960 Renderer::VectorSwapRemoveAt
template void __fastcall Renderer::VectorSwapRemoveAt(std::vector<General::SafePointer<Renderer::ObjectNodeLightReference> >*, void*, unsigned int);
