#pragma once
#include "Graphics/IMemoryFootprint.h"
#include "ECBase/ECString.h"
#include "WStringMap.h"
#include <string>
namespace Graphics
{
class MaterialLogicBlock;
class MaterialTechnique;

class MaterialSemantic : public IMemoryFootprint
{
  public:
    MaterialSemantic();
    virtual ~MaterialSemantic();
    virtual void GetMemoryFootprint(int *, int *);
    __int64 GetCategories();
    MaterialTechnique *GetTechnique();
    int GetId();                 // 0x004F6A90 (folded getter of +0x3C)
    bool IsValid();              // 0x004F6A70 (folded getter of +0x38)
    ECBase::ECString *GetName(); // 0x006EF100 (folded: lea eax,[ecx+4])
    void SetTechniqueTree(MaterialLogicBlock *tree);
    void SelectTechnique();
    void NotifyPasses(void *);
    void AddCategories(unsigned int, unsigned int);
    void RemoveCategories(unsigned int, unsigned int);
    bool Validate();
    void SetCategories(const ECBase::ECString &);
    static int NameToId(const ECBase::ECString &);
    void SetName(const ECBase::ECString &);
    static int s_nextInstanceId;
    static int s_nextNameId;
    static WStringMap<int> s_idsByName;
    ECBase::ECString name;

    MaterialLogicBlock *techniqueTree;
    MaterialTechnique *selectedTechnique;
    int instanceId;
    int unk2C;
    union {
        unsigned long long categories;
        struct
        {
            unsigned int categoriesLow, categoriesHigh;
        };
        struct
        {
            unsigned int categoriesLo, categoriesHi;
        };
    };
    bool isValid;
    unsigned char pad39[3];
    int id;
};
} // namespace Graphics

// Free functions defined in MaterialSemantic.cpp, declared here once for all users.
namespace Graphics
{
unsigned long long ParseMaterialCategories(const wchar_t *);
} // namespace Graphics

namespace Graphics
{
unsigned long long ParseMaterialCategory(const wchar_t *);
} // namespace Graphics
