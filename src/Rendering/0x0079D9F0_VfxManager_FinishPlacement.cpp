// Candidate for 0x0079D9F0 VfxManager::FinishPlacement

#include "CCVisualEffectPool.h" // verified class header (tools/adopt.py)
class Virt
{
  public:
    virtual void *v00();
    virtual void *v04();
    virtual void *v08();
    virtual void *v0C();
    virtual void *v10();
    virtual void *v14();
    virtual void *v18();
    virtual void *v1C();
    virtual void *v20();
    virtual void *v24();
    virtual void *v28();
    virtual void *v2C();
    virtual void *v30();
    virtual void *v34();
    virtual void *v38();
    virtual void *v3C();
    virtual void *v40();
    virtual void *v44();
    virtual void *v48();
    virtual void *v4C();
    virtual void *v50();
    virtual void *v54();
    virtual void *v58();
    virtual void *v5C();
    virtual void *v60();
    virtual void *v64();
    virtual void *v68();
    virtual void *v6C();
    virtual void *v70();
    virtual void *v74();
    virtual void *v78();
    virtual void *v7C();
    virtual void *v80();
    virtual void *v84();
    virtual void *v88();
    virtual void *v8C();
    virtual void *v90();
    virtual void *v94();
    virtual void *v98();
    virtual void *v9C();
    virtual void *vA0();
    virtual void *vA4();
    virtual void *vA8();
    virtual void *vAC();
    virtual void *vB0();
    virtual void *vB4();
    virtual void *vB8();
    virtual void *vBC();
    virtual void *vC0();
    virtual void *vC4();
    virtual void *vC8();
    virtual void *vCC();
    virtual void *vD0();
    virtual void *vD4();
    virtual void *vD8();
    virtual void *vDC();
    virtual void *vE0();
    virtual void *vE4();
    virtual void *vE8();
    virtual void *vEC();
    virtual void *vF0();
    virtual void *vF4();
    virtual void *vF8();
    virtual void *vFC();
    virtual void *v100();
    virtual void *v104();
    virtual void *v108();
    virtual void *v10C();
    virtual void *v110();
    virtual void *v114();
    virtual void *v118();
    virtual void *v11C();
    virtual void *v120();
    virtual void *v124();
    virtual void *v128();
    virtual void *v12C();
    virtual void *v130();
    virtual void *v134();
    virtual void *v138();
    virtual void *v13C();
    virtual void *v140();
    virtual void *v144();
    virtual void *v148();
    virtual void *v14C();
    virtual void *v150();
    virtual void *v154();
    virtual void *v158();
    virtual void *v15C();
    virtual void *v160();
    virtual void *v164();
    virtual void *v168();
    virtual void *v16C();
    virtual void *v170();
    virtual void *v174();
    virtual void *v178();
    virtual void *v17C();
    virtual void *v180();
    virtual void *v184();
    virtual void *v188();
    virtual void *v18C();
    virtual void *v190();
    virtual void *v194();
    virtual void *v198();
    virtual void *v19C();
    virtual void *v1A0();
    virtual void *v1A4();
    virtual void *v1A8();
    virtual void *v1AC();
    virtual void *v1B0();
    virtual void *v1B4();
    virtual void *v1B8();
    virtual void *v1BC();
    virtual void v1C0(void *p);
};

// Bind the effect methods omitted from the pool header to their MSVC symbols.
#pragma warning(push)
#pragma warning(disable : 4483)
extern "C" int __cdecl __identifier("?AdvancePhase@CCVisualEffect@@QAEHXZ")(CCVisualEffect *);
extern "C" void __cdecl __identifier("?SetPosition@CCVisualEffect@@QAEXPBX@Z")(CCVisualEffect *, const void *);
typedef int(__thiscall *AdvancePhaseMethod)(CCVisualEffect *);
typedef void(__thiscall *SetPositionMethod)(CCVisualEffect *, const void *);

inline int AdvancePhase(CCVisualEffect *effect)
{
    return reinterpret_cast<AdvancePhaseMethod>(&__identifier("?AdvancePhase@CCVisualEffect@@QAEHXZ"))(effect);
}

inline void SetPosition(CCVisualEffect *effect, const void *pos)
{
    reinterpret_cast<SetPositionMethod>(&__identifier("?SetPosition@CCVisualEffect@@QAEXPBX@Z"))(effect, pos);
}
#pragma warning(pop)

class CClientExoApp
{
  public:
    unsigned int GetAreaById(unsigned int id);
};

namespace Core
{
class VectorHolder : public std::vector<unsigned int>
{
  public:
    bool VectorContains(unsigned int *value);
    template <class T> void VectorRemoveValue(T value);
};
} // namespace Core

extern CClientExoApp *g_clientExoApp;

class VfxManager
{
  public:
    CCVisualEffectPool pool;
    Core::VectorHolder list44;
    bool AddEffectToScene(void *effect, void *ownerInterface);
    bool SyncEffectToOwner(void *effect);
    bool AttachToOwnerModel(void *effect, unsigned int ownerId, void *ownerModel);
    void FinishPlacement(void **effectHolder, unsigned int ownerId, bool loaded, unsigned int crustTarget);
};

// FUNCTION: 0x0079D9F0
void VfxManager::FinishPlacement(void **effectHolder, unsigned int ownerId, bool loaded, unsigned int crustTarget)
{
    if (*effectHolder == 0)
    {
        return;
    }
    if (loaded)
    {
        if (list44.VectorContains((unsigned int *)effectHolder))
        {
            if (!AddEffectToScene(*effectHolder, (void *)crustTarget))
                goto remove;
            unsigned int area = g_clientExoApp->GetAreaById(ownerId);
            if (area == 0)
            {
                loaded &= AttachToOwnerModel(*effectHolder, ownerId, (void *)crustTarget);
                SyncEffectToOwner(*effectHolder);
            }
            if (!loaded)
                goto remove;
            if (*(int *)((char *)*effectHolder + 0x448) != 1)
            {
                AdvancePhase(static_cast<CCVisualEffect *>(*effectHolder));
            }
            *(int *)((char *)*effectHolder + 0x448) = 3;
            if (area != 0)
            {
                SetPosition(static_cast<CCVisualEffect *>(*effectHolder), (char *)*effectHolder + 0x120);
                ((Virt *)*effectHolder)->v1C0((char *)*effectHolder + 0x130);
            }
        }
        if (list44.VectorContains((unsigned int *)effectHolder))
        {
            return;
        }
    }
remove:
    list44.VectorRemoveValue<void *>(effectHolder);
    pool.Release(effectHolder);
}
