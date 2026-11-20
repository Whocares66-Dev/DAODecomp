namespace Graphics {
class MaterialPass {};
class MaterialEffectPass { public: bool Validate(); };
}
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> class ECDynArray {
public:
 T* first; T* last;
 static T s_default;
 unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
 __forceinline T& operator[](unsigned n) { if (!(n < size())) _invalid_parameter_noinfo(); return *(first + n); }
 T* At(unsigned index) { if (first && index < size()) return &(*this)[index]; return &s_default; }
};
}
namespace Graphics {
class MaterialTechnique {
public:
 int pad0[8]; bool unk20; char pad21[0x13];
 ECBase::ECDynArray<MaterialPass*> passes;
 bool Validate();
};
}
// FUNCTION: 0x00506F00
bool Graphics::MaterialTechnique::Validate() {
 if (passes.size() == 0) unk20 = false;
 int count = passes.size();
 for (unsigned i = 0; i < (unsigned)count; ++i) {
  MaterialEffectPass* pass = (MaterialEffectPass*)*passes.At(i);
  if (!pass->Validate()) { unk20 = false; break; }
 }
 return unk20;
}

