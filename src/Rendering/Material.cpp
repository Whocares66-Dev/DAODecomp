// The original translation unit of the object 0x00503140..0x00503950 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include <limits>
#include "Graphics.h"
#include "Math/Vector3f.h"
#include "Math/Matrix4x4f.h"
#include "Graphics/Material.h"
#include "Graphics/MaterialSemantic.h"
#include "Graphics/MaterialTechnique.h"
#include "Multithreading/ScopedLock.h"
#include "Multithreading/SynchSafePointerList.h"

// the folded zero-initialising constructor 0x005389F0
Graphics::TechniquePassState::TechniquePassState()
{
    data[0] = 0;
    data[1] = 0;
    *reinterpret_cast<unsigned char *>(&data[2]) = 0;
}

extern "C" void __cdecl _invalid_parameter_noinfo();

// The verified empty destructor is inline at this call site in the executable.

// the exe calls push_back out of line (0x0049D170, one folded body for 4-byte
// elements)

__forceinline bool validateMaterial(Graphics::Material *m)
{
    int count = m->semantics.size();
    if (count == 0)
        m->isValid = false;
    if (m->defaultSemantic == 0)
        m->isValid = false;
    if (m->isValid)
    {
        unsigned int n = m->semantics.size();
        bool r = false;
        while (n != 0)
        {
            --n;
            if (!m->semantics[n]->IsValid())
                m->isValid = false;
            else
                r = true;
        }
        m->isValid = r;
        return r;
    }
    return *(volatile bool *)&m->isValid;
}

int Graphics::Material::s_nextSerial;
bool g_materialGlobalFlag;

// FUNCTION: 0x00503110
bool Graphics::Material::SetDefaultSemantic(MaterialSemantic *semantic)
{
    defaultSemantic = semantic;
    return true;
}

// FUNCTION: 0x00503120
void Graphics::SetMaterialGlobalFlag(bool value)
{
    g_materialGlobalFlag = value;
}

// FUNCTION: 0x00503130
bool Graphics::GetMaterialGlobalFlag()
{
    return g_materialGlobalFlag;
}

// FUNCTION: 0x00503140
void *Graphics::Material::FindSemanticByName(void *name)
{
    MaterialSemantic *result = 0;
    if (semantics.RawFirst() != 0)
    {
        unsigned int i = semantics.RawLast() - semantics.RawFirst();
        if (i != 0)
        {
            do
            {
                --i;
                MaterialSemantic *sem = semantics[i];
                if (sem->GetName()->EqualsNoCase(*(ECBase::ECString *)name))
                {
                    result = sem;
                    break;
                }
            } while (i != 0);
        }
    }
    return result;
}

// FUNCTION: 0x005031C0
void *Graphics::Material::FindSemanticById(int id)
{
    MaterialSemantic *result = 0;
    if (semantics.RawFirst() != 0)
    {
        unsigned int i = semantics.RawLast() - semantics.RawFirst();
        if (i != 0)
        {
            do
            {
                --i;
                MaterialSemantic *sem = semantics[i];
                if (sem->GetId() == id)
                {
                    result = sem;
                    break;
                }
            } while (i != 0);
        }
    }
    return result;
}

// FUNCTION: 0x00503240
bool Graphics::Material::Validate()
{
    return validateMaterial(this);
}

// FUNCTION: 0x005032D0
void Graphics::Material::RebindPasses()
{
    int n = semantics.size();
    for (int i = 0; i < n; ++i)
    {
        if (semantics[i]->GetTechnique())
        {
            ECBase::ECDynArray<MaterialPass *> *passes =
                (ECBase::ECDynArray<MaterialPass *> *)((MaterialTechnique *)semantics[i]->GetTechnique())->GetPasses();
            for (unsigned int j = 0; j < passes->size(); ++j)
            {
                (*passes)[j]->Rebind();
            }
        }
    }
}

// FUNCTION: 0x005033B0
void Graphics::Material::SelectTechniques()
{
    int i;
    int n = semantics.size();
    for (i = 0; i < n; ++i)
    {
        semantics[i]->SelectTechnique();
    }
    RebindPasses();
}

// FUNCTION: 0x00503410
void Graphics::Material::GetMemoryFootprint(int *systemBytes, int *otherBytes)
{
    int *piVar2 = systemBytes;
    *piVar2 = 0;
    *otherBytes = 0;
    *piVar2 = *piVar2 + GetListByteSize() + 0x78;
    *piVar2 = *piVar2 + name.size() * 2;
    int count = semantics.size();
    int i = 0;
    if (count > 0)
    {
        do
        {
            Graphics::MaterialSemantic **elem = &semantics[i];
            int a, b;
            (*elem)->GetMemoryFootprint(&a, &b);
            *piVar2 = *piVar2 + a;
            *otherBytes = *otherBytes + b;
            i = i + 1;
        } while (i < count);
    }
}

// FUNCTION: 0x005034C0
void Graphics::Material::VisitPassShaders(void *device)
{
    for (unsigned int i = 0; i < (unsigned int)semantics.size(); ++i)
    {
        semantics[i]->NotifyPasses(device);
    }
}

// FUNCTION: 0x00503520
void Graphics::Material::AddSemantic(MaterialSemantic *semantic)
{
    if (semantic != 0)
    {
        unsigned count = semantics.size();
        unsigned i = count;
        while (i != 0)
        {
            --i;
            MaterialSemantic *elem = semantics[i];
            if (*elem->GetName() == *semantic->GetName())
            {
                return;
            }
        }
        bool isDefault = *semantic->GetName() == s_defaultSemanticName;
        if (isDefault || count == 0)
        {
            SetDefaultSemantic(semantic);
        }
        semantics.push_back(semantic);
    }
}

// FUNCTION: 0x005035E0
void Graphics::Material::DeleteSemantics()
{
    ECBase::ECDynArray<MaterialSemantic *> *v = &semantics;
    if (v->RawFirst() != 0)
    {
        int n = v->RawLast() - v->RawFirst();
        if (n != 0)
        {
            do
            {
                n = n - 1;
                Graphics::MaterialSemantic *s = (*v)[n];
                if (s)
                    delete s;
                (*v)[n] = 0;
            } while (n != 0);
        }
    }
    v->Clear(false);
    this->isValid = true;
}

// FUNCTION: 0x00503670 Multithreading::SynchSafePointerList<Graphics::Material>::SynchSafePointerList
// FUNCTION: 0x005036C0 Multithreading::SynchSafePointerList<Graphics::Material>::~SynchSafePointerList

// FUNCTION: 0x00503780
Graphics::Material::Material() : Multithreading::SynchSafePointerListBase(), defaultSemantic(0)
{
    isValid = true;
    serial = s_nextSerial++;
}

// FUNCTION: 0x00503860
Graphics::Material::~Material()
{
    DeleteSemantics();
}

float DAT_00c310fc = std::numeric_limits<float>::infinity();
double DAT_00c31100 = std::numeric_limits<double>::infinity();

// FUNCTION: 0x00ACF1D0 `dynamic initializer for 'DAT_00c310fc''
// FUNCTION: 0x00ACF1E0 `dynamic initializer for 'DAT_00c31100''

ECBase::ECString Graphics::Material::s_defaultSemanticName(L"Default");

// folded in the exe with Stub::GetAddress_0x1C (0x004FE8F0)
ECBase::ECString *Graphics::Material::GetName()
{
    return &name;
}

// folded in the exe with Stub::GetAddress_0x8 (0x004F9390)
ECBase::ECDynArray<Graphics::MaterialSemantic *> *Graphics::Material::GetSemantics()
{
    return &semantics;
}

// folded in the exe with Stub::GetDword_0x18 (0x0096BDF0)
Graphics::MaterialSemantic *Graphics::Material::GetDefaultSemantic()
{
    return defaultSemantic;
}

// folded in the exe with Stub::GetByte_0x38 (0x004F6A70)
bool Graphics::Material::IsValid()
{
    return isValid;
}

template __declspec(noinline) bool std::vector<Multithreading::SynchSafePointer<void> *>::empty() const;

template <class T> Multithreading::SynchSafePointerList<T>::SynchSafePointerList()
{
    this->strongCount = 0;
}

template <class T> Multithreading::SynchSafePointerList<T>::~SynchSafePointerList()
{
    Multithreading::SynchSafePointerList<T> *self = this;
    Multithreading::ScopedLock lock(&self->mutex, false);
    lock.Lock(-1);
    ECBase::ECDynArray<Multithreading::SynchSafePointer<void> *> *v = &self->holders;
    while (!v->empty())
    {
        ((Multithreading::SynchSafePointer<T> *)v->Back())->operator=(0);
        v = &self->holders;
    }
}
