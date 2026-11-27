#pragma once

#include "AnimBase.h"

namespace Graphics { class IBaseObject; }
class AnimBaseWield : public AnimBase {
public:
    AnimBaseWield();
    static bool ApplyHeraldry(AnimBaseWield* wield, int slot, unsigned char heraldryId);  // 0x006A1290
    void ResetWeaponLods(unsigned char slot);  // 0x00A66950
    Graphics::IBaseObject* GetWeapon(int slot);  // 0x00A66B40
    bool DetachWeapon(int slot);  // 0x00A66E70
    void UnloadWeapons();  // 0x00A66ED0
    bool LoadWeapon(void* name, int slot, void* a, void* b, void* c);  // 0x00A672F0
    bool ApplyWeaponTint(void* tint, unsigned char slot);  // 0x00A67510 (ret 8; the slot a byte: sub bl,3 on [esp+..], DAOAddressLibrary ghidra_fixes signature)
    bool SetWeaponHeraldryMap(unsigned char slot, void* heraldryMap);  // 0x00A675D0 (ret 8; ghidra_fixes signature)
    virtual void RemoveWeaponsFromScene();
    virtual ~AnimBaseWield();
    virtual void AddToScene(void* scene);
    virtual void RemoveFromScene();
    virtual void Unload();
    virtual bool SetOpacity(float alpha, bool flag);  // 0x00A66FB0: returns AnimBase::SetOpacity's result (call 0x00A61900, eax kept to ret 8)
    virtual void SetTintColor(const Vector3* color, bool skipCompare);
    virtual void SetColorAlpha(float a);
    virtual void SetColor(void* colour);
    virtual unsigned int GetModelStateBits();
    virtual bool SetFlaggedMeshValue(int v);
    virtual void ForwardModel37(unsigned int arg);
    virtual void UpdateModelLoads();
    virtual char LodLevelFromBand(int level, int band);
    virtual void ReleaseModelLod(int lod);
    virtual void SetModelFlags(unsigned int bits);
    virtual void ClearModelFlags(unsigned int bits);
    virtual bool SetWeaponTrailsEnabled(bool enabled);
    virtual void SetModelVisibleFlag();
    virtual void RequestModelLod(int lod, bool keep, bool async);
    class AnimModelLods* weaponLods[2]; // +0x230
    int weaponAttachIndex[2];          // +0x238
};

// Factory 0x00A61770 allocates 0x240; the constructor fills +0x230..+0x23F.
typedef char AnimBaseWield_size_must_be_0x240[sizeof(AnimBaseWield) == 0x240 ? 1 : -1];
