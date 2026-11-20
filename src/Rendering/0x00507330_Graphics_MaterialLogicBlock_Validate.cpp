extern "C" void __cdecl _invalid_parameter_noinfo();
namespace Graphics { class MaterialLogicBlock; }
namespace ECBase {
template<class T> class ECDynArray {
public:
 int unk0; T* first; T* last; int unkC;
 static T s_default;
 unsigned size() const { if (!first) return 0; return last - first; }
 __forceinline T& Checked(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
 T& operator[](unsigned i) { if (first != 0 && i < size()) return Checked(i); return s_default; }
};
}
namespace Graphics { class MaterialTechnique { public: unsigned char ValidatePasses(); }; }
namespace Graphics {
class MaterialLogicBlock {
public:
 int unk0; ECBase::ECDynArray<MaterialLogicBlock*> children; MaterialTechnique* technique14; bool flag18;
 bool Validate();
};
}
// FUNCTION: 0x00507330
bool Graphics::MaterialLogicBlock::Validate() {
 if (technique14) {
  if (children.size()) flag18 = false;
  if (!technique14->ValidatePasses()) flag18 = false;
 }
 if (flag18 && children.first) {
  unsigned i = children.last - children.first;
  while (i) {
   --i;
   if (!children[i]->Validate()) { flag18 = false; break; }
  }
 }
 return flag18;
}



