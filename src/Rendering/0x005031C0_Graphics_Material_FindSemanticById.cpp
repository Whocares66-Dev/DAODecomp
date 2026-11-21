extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
 int count() const { return first == 0 ? 0 : last - first; }
 T* At(unsigned int index) { if (first != 0) { if (index < (unsigned int)count()) return &(*this)[index]; } return &s_default; }
 __forceinline T& operator[](unsigned int n) { if (!(n < (unsigned int)count())) _invalid_parameter_noinfo(); return *(first + n); }
 int alval; T* first; T* last; T* end; static T s_default;
};
}
namespace Graphics {
class MaterialSemantic { public: int GetDword_0x3C(); };
class Material { public: char pad0[8]; std::vector<MaterialSemantic*> semantics; void* FindSemanticById(int id); };
}
// FUNCTION: 0x005031C0
void* Graphics::Material::FindSemanticById(int id) {
 MaterialSemantic* result = 0;
 if (semantics.first != 0) {
  unsigned int i = semantics.last - semantics.first;
  if (i != 0) {
   do {
    --i;
    MaterialSemantic* sem = *semantics.At(i);
    if (sem->GetDword_0x3C() == id) { result = sem; break; }
   } while (i != 0);
  }
 }
 return result;
}
