#include <vector>
namespace Renderer { class ObjectNodeLightReference; }
namespace General {
template<class T> class SafePointer {
public:
 int unk0, unk4;
 SafePointer(void*);
 ~SafePointer() {}
 SafePointer(const SafePointer& s) : unk0(s.unk0), unk4(s.unk4) {}
 SafePointer& operator=(const SafePointer&);
};
}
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
