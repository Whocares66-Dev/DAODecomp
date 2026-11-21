namespace Graphics {
class IRenderableNode { public:
 virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C(); virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual int GetKind();
}; }
namespace PtrVector_AtOrDefault { extern Graphics::IRenderableNode* s_default; }
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> struct ECDynArray {
 T* first; T* last; T* end; int unkC;
 __forceinline unsigned size() const { if (!first) return 0; return last-first; }
 __forceinline T& operator[](unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
 __forceinline T* AtOrDefault(unsigned i) { if(i < size()) return &(*this)[i]; return &PtrVector_AtOrDefault::s_default; }
}; }
namespace GraphicsStructures {
class Object { public: void* GetSingleMeshInterface(); private:
 int pad0[0x5c/4]; ECBase::ECDynArray<Graphics::IRenderableNode*> renderableNodes;
}; }
// FUNCTION: 0x00545C90
void* GraphicsStructures::Object::GetSingleMeshInterface() {
 char* found = 0;
 int count = renderableNodes.size();
 for (int i=0; i<count; ++i) {
 Graphics::IRenderableNode* node = *renderableNodes.AtOrDefault(i);
 if(node->GetKind()==1) { if(found) return 0; found=(char*)node-0x180; }
 }
 return found ? found+0x1ac : 0;
}

