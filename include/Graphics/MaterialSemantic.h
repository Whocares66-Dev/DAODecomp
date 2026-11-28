#pragma once
#include "Graphics/IMemoryFootprint.h"
#include "ECBase/ECString.h"
#include "WStringMap.h"
#include <string>
namespace Graphics
{
class MaterialLogicBlock; // Graphics/MaterialLogicBlock.h; the semantic only
                          // holds its technique tree

class MaterialSemantic : public IMemoryFootprint
{
  public:
    MaterialSemantic();
    virtual ~MaterialSemantic();
    virtual void GetMemoryFootprint(int *, int *);
    __int64 GetCategories();
    int GetTechnique();
    void SetTechniqueTree(void *);
    void SelectTechnique();
    void NotifyPasses(void *);
    void AddCategories(unsigned int, unsigned int);
    void RemoveCategories(unsigned int, unsigned int);
    bool Validate();
    void SetCategories(const ECBase::ECString &);
    static int NameToId(const void *);
    static int NameToId(const ECBase::ECString &);
    static int NameToId(const std::wstring &);
    void SetName(const ECBase::ECString &);
    static int s_nextInstanceId;
    static int s_nextNameId;
    static WStringMap<int> s_idsByName;
    ECBase::ECString name;

    union {
        MaterialLogicBlock *unk20;
        void *techniqueTree;
    };
    union {
        int unk24;
        void *technique;
    };
    int instanceId;
    int unk2C;
    union {
        __int64 unk30;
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
    bool unk38;
    unsigned char pad39[3];
    int id;
};
} // namespace Graphics
