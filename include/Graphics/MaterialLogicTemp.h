#pragma once
extern "C" void __cdecl _invalid_parameter_noinfo();
extern void* DAT_00c31250;
namespace std {
struct wstring { int pad[7]; wstring(); wstring(const wchar_t*); ~wstring(); };
template<class T> struct vector {
 int unk00; T* first; T* last; T* end;
 vector(unsigned int n = 0);
 unsigned int size() const { return first == 0 ? 0 : last - first; }
 T& operator[](unsigned int i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
 void _Tidy() throw(); ~vector() { _Tidy(); }
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
 T& At(unsigned int idx) { if (idx < this->size()) return (*this)[idx]; return *(T*)&DAT_00c31250; }
};
}
namespace Graphics {
class MaterialTechnique { public: bool Validate(); };
class MaterialLogicBlock;
class MaterialBuilderTemp {
public:
 MaterialBuilderTemp(unsigned int kind);
 virtual ~MaterialBuilderTemp() {}
 virtual void Build() = 0;
 virtual void ReadAttributes(const wchar_t**) = 0;
 virtual void vf0C();
 int unk04;
};
class MaterialLogicTemp : public MaterialBuilderTemp {
public:
 MaterialLogicTemp();
 virtual ~MaterialLogicTemp();
 virtual void Build();
 virtual void ReadAttributes(const wchar_t** attributes);
 virtual void vf10();
 virtual void* vf14();
 virtual void SetName(const std::wstring&);
 virtual void SetTechnique(void* child);
 virtual void AddPass(unsigned int child);
 virtual void AddTestFlags(unsigned int flags);
 __forceinline unsigned size() const { return data.size(); }
 std::wstring name;
 ECBase::ECDynArray<MaterialLogicTemp*> data;
 unsigned int unk34;
 MaterialLogicBlock* unk38;
 union { MaterialLogicTemp* technique; unsigned int unk3C; };
};
}
