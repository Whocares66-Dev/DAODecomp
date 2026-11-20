extern "C" void __cdecl _invalid_parameter_noinfo();
namespace Graphics { class MaterialSemantic { public: bool Validate(); }; }
namespace std {
template<class T> class vector {
public:
 int alval; T* first; T* last; T* end;
 static T s_default;
 int count() const { return first == 0 ? 0 : last-first; }
 T* At(unsigned int i) { if (first != 0) { if (i < (unsigned int)count()) return &(*this)[i]; } return &s_default; }
 __forceinline T& operator[](unsigned int i) { if (!(i < (unsigned int)count())) _invalid_parameter_noinfo(); return *(first+i); }
};
}
namespace Graphics { class Material { public:
 char pad0[8]; std::vector<MaterialSemantic*> semantics; void* unk18; char pad1[0x1c]; bool unk38;
 bool Validate();
}; }
__forceinline bool validateMaterial(Graphics::Material* m) {
 int count = m->semantics.count();
 if (count == 0) m->unk38 = false;
 if (m->unk18 == 0) m->unk38 = false;
 if (m->unk38) {
  unsigned int n = m->semantics.count();
  bool r = false;
  while (n != 0) {
   --n;
   if (!(*m->semantics.At(n))->Validate()) m->unk38 = false;
   else r = true;
  }
  m->unk38 = r;
  return r;
 }
 return *(volatile bool*)&m->unk38;
}




// FUNCTION: 0x00503240
bool Graphics::Material::Validate() { return validateMaterial(this); }
