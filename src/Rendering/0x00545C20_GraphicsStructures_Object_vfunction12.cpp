extern "C" void __cdecl _invalid_parameter_noinfo();
namespace Graphics {
class IRenderableNode {
public:
 virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
 virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual int GetKind();
 int pad4[9]; int field_0x28;
};
}
namespace PtrVector_AtOrDefault { extern Graphics::IRenderableNode* s_default; }
namespace ECBase {
template<class T> class ECDynArray {
public:
 T* first; T* last;
 __forceinline unsigned size() const { if (!first) return 0; return last-first; }
 __forceinline T& operator[](unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
__forceinline T* AtOrDefault(unsigned i) { if (i < size()) return &(*this)[i]; return &PtrVector_AtOrDefault::s_default; }
};
}
namespace GraphicsStructures {
class Object {
public:
 void vfunction12(int value);
 int pad0[0x5c/4]; ECBase::ECDynArray<Graphics::IRenderableNode*> renderableNodes;
};
}
// FUNCTION: 0x00545C20
void GraphicsStructures::Object::vfunction12(int value) {
 unsigned count = renderableNodes.size();
 for (unsigned i = 0; i < count; ++i) {
  Graphics::IRenderableNode* node = *renderableNodes.AtOrDefault(i);
  if (node->GetKind() == 1) node->field_0x28 = value;
 }
}

