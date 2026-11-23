#pragma optimize("", off)
#define throw(...)
#include "ECBase/ECString.h"
#undef throw
#pragma optimize("", on)
namespace MaterialStorage { typedef ECBase::ECString wstring; }
#define std MaterialStorage
#define MATERIAL_STRING_0 MaterialString
#define MATERIAL_STRING_1 MaterialString
#define MATERIAL_STRING_2 MaterialString
#define MATERIAL_STRING_3 MaterialString
#define MATERIAL_STRING_4 MaterialString
#define MATERIAL_STRING_5 MaterialString
#define MATERIAL_STRING_6 wstring
#define MATERIAL_STRING_7 wstring
#define MATERIAL_JOIN_IMPL(a, b) a##b
#define MATERIAL_JOIN(a, b) MATERIAL_JOIN_IMPL(a, b)
#define wstring MATERIAL_JOIN(MATERIAL_STRING_, __COUNTER__)
#include "../../include/Graphics/Material.h"
#undef wstring
#undef std
// The verified empty destructor is inline at this call site in the executable.
inline Graphics::IMemoryFootprint::~IMemoryFootprint() {}
extern "C" void __cdecl _invalid_parameter_noinfo();



class Stub {
public:
    void* GetAddress_0x4();

};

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

class Core { public: template<class T> void VectorClear(bool release); };

int Graphics::Material::s_nextSerial;

// From src/Rendering/0x00503110_Graphics_Material_SetDefaultSemantic.cpp
// FUNCTION: 0x00503110
bool Graphics::Material::SetDefaultSemantic(void* semantic) {
    unk18 = semantic;
    return true;
}

// From src/Rendering/0x00503140_Graphics_Material_FindSemanticByName.cpp
// FUNCTION: 0x00503140
void* Graphics::Material::FindSemanticByName(void* name) {
    Stub* result = 0;
    if (semantics.first != 0) {
        unsigned int i = semantics.last - semantics.first;
        if (i != 0) {
            do {
                --i;
                Stub* sem = (Stub*)*semantics.At(i);
                if (((ECBase::ECString*)sem->GetAddress_0x4())->EqualsNoCase((ECBase::ECString*)name)) {
                    result = sem;
                    break;
                }
            } while (i != 0);
        }
    }
    return result;
}

// From src/Rendering/0x005031C0_Graphics_Material_FindSemanticById.cpp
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

// From src/Rendering/0x00503240_Graphics_Material_Validate.cpp
// FUNCTION: 0x00503240
bool Graphics::Material::Validate() { return validateMaterial(this); }

// From src/Rendering/0x005032D0_Graphics_Material_RebindPasses.cpp
// FUNCTION: 0x005032D0
void Graphics::Material::RebindPasses() {
    int n = semantics.count();
    for (int i = 0; i < n; ++i) {
        if ((*semantics.At(i))->GetTechnique()) {
            ECBase::ECDynArray<MaterialPass*>* passes = (*semantics.At(i))->GetTechnique()->vf0C();
            for (unsigned int j = 0; j < passes->size(); ++j) {
                (*passes->At(j))->vf14();
            }
        }
    }
}

// From src/Rendering/0x005033B0_Graphics_Material_SelectTechniques.cpp
// FUNCTION: 0x005033B0
void Graphics::Material::SelectTechniques() {
    int i;
    int n = semantics.count();
    for (i = 0; i < n; ++i) {
        (*semantics.At(i))->SelectTechnique();
    }
    RebindPasses();
}

// From src/Rendering/0x00503410_Graphics_Material_GetMemoryFootprint.cpp
// FUNCTION: 0x00503410
void Graphics::Material::GetMemoryFootprint(int* systemBytes, int* otherBytes) {
    int* piVar2 = systemBytes;
    *piVar2 = 0;
    *otherBytes = 0;
    *piVar2 = *piVar2 + GetVectorByteSize_0x8() + 0x78;
    *piVar2 = *piVar2 + unk1C.size() * 2;
    int count = semantics.count();
    int i = 0;
    if (count > 0) {
        do {
            Graphics::MaterialSemantic** elem = semantics.At(i);
            int a, b;
            (*elem)->GetMemoryFootprint(&a, &b);
            *piVar2 = *piVar2 + a;
            *otherBytes = *otherBytes + b;
            i = i + 1;
        } while (i < count);
    }
}

// From src/Rendering/0x005034C0_Graphics_Material_VisitPassShaders.cpp
// FUNCTION: 0x005034C0
void Graphics::Material::VisitPassShaders(void* device) {
    for (unsigned int i = 0; i < (unsigned int)semantics.count(); ++i) {
        (*semantics.At(i))->NotifyPasses(device);
    }
}

// From src/Rendering/0x00503520_Graphics_Material_AddSemantic.cpp
// FUNCTION: 0x00503520
void Graphics::Material::AddSemantic(MaterialSemantic* semantic) {
    if (semantic != 0) {
        unsigned count = semantics.size();
        unsigned i = count;
        while (i != 0) {
            --i;
            void* elem = (void*)*semantics.At(i);
            if (((ECBase::ECString*)((Stub*)elem)->GetAddress_0x4())->operator==(*(ECBase::ECString*)((Stub*)semantic)->GetAddress_0x4())) {
                return;
            }
        }
        bool isDefault = ((ECBase::ECString*)((Stub*)semantic)->GetAddress_0x4())->operator==(*(ECBase::ECString*)&s_defaultSemanticName);
        if (isDefault || count == 0) {
            SetDefaultSemantic(semantic);
        }
        semantics.push_back(semantic);
    }
}

// From src/Rendering/0x005035E0_Graphics_Material_DeleteSemantics.cpp
// FUNCTION: 0x005035E0
void Graphics::Material::DeleteSemantics() {
    MaterialStorage::vector<MaterialSemantic*>* v = &semantics;
    if (v->first != 0) {
        int n = v->last - v->first;
        if (n != 0) {
            do {
                n = n - 1;
                Graphics::MaterialSemantic* s = *v->At(n);
                if (s) delete s;
                *v->At(n) = 0;
            } while (n != 0);
        }
    }
    ((Core*)v)->VectorClear<Graphics::MaterialSemantic*>(false);
    this->unk38 = true;
}

// From src/Rendering/0x00503780_Graphics_Material_Material.cpp
// FUNCTION: 0x00503780
Graphics::Material::Material() : Multithreading::SynchSafePointerListBase(), unk18(0) {
    unk38 = true;
    serial = s_nextSerial++;
}

// From src/Rendering/0x00503860_Graphics_Material_Material.cpp
// FUNCTION: 0x00503860

Graphics::Material::~Material() {
    DeleteSemantics();
}










