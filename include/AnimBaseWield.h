#pragma once

#include "AnimBase.h"
namespace ECBase { class ECString; }
class TintBlock;

namespace Graphics
{
class IBaseObject;
}
class AnimBaseWield : public AnimBase
{
  public:
    AnimBaseWield(); // 0x00A66880
    static bool ApplyHeraldry(AnimBaseWield *wield, int slot,
                              unsigned char heraldryId); // 0x006A1290
    void ResetWeaponLods(unsigned char slot);            // 0x00A66950
    Graphics::IBaseObject *GetWeapon(int slot);          // 0x00A66B40
    bool AttachWeaponToNode(unsigned int slot, unsigned int attachmentRow, unsigned short appearance, char gender,
                            unsigned int baseItem,
                            unsigned int weaponItem); // 0x00A66B70
    bool DetachWeapon(int slot);                      // 0x00A66E70
    void UnloadWeapons();                             // 0x00A66ED0
    bool LoadWeapon(ECBase::ECString *name, int slot, int a, int b,
                    int c); // 0x00A672F0
    bool ApplyWeaponTint(TintBlock *tint,
                         unsigned char slot); // 0x00A67510 (ret 8; the slot a byte: sub bl,3 on [esp+..],
                                              // DAOAddressLibrary ghidra_fixes signature)
    bool SetWeaponHeraldryMap(unsigned char slot,
                              const ECBase::ECString &heraldryMap); // 0x00A675D0
    virtual void RemoveWeaponsFromScene();                          // 0x00A66AF0
    virtual ~AnimBaseWield();                                       // 0x00A67230
    virtual void AddToScene(Graphics::ISceneInstance *scene);                           // 0x00A66A90
    virtual void RemoveFromScene();                                 // 0x00A66930
    virtual void Unload();                                          // 0x00A67220
    virtual bool SetOpacity(float alpha,
                            bool flag); // 0x00A66FB0: returns AnimBase::SetOpacity's result
                                        // (call 0x00A61900, eax kept to ret 8)
    virtual void SetTintColor(const Vector3 *color,
                              bool skipCompare);                  // 0x00A67010
    virtual void SetColorAlpha(float a);                          // 0x00A67080
    virtual void SetColor(float *colour);                          // 0x00A670D0
    virtual unsigned int GetModelStateBits();                     // 0x00A67130
    virtual bool SetFlaggedMeshValue(int v);                      // 0x00A67180
    virtual void ForwardModel37(IRoomLayout *arg);                // 0x00A671D0
    virtual void UpdateModelLoads();                              // 0x00A66990
    virtual char LodLevelFromBand(int level, bool band);          // 0x00A669C0
    virtual void ReleaseModelLod(int lod);                        // 0x00A66A00
    virtual void SetModelFlags(unsigned int bits);                // 0x00A66F10
    virtual void ClearModelFlags(unsigned int bits);              // 0x00A66F60
    virtual void SetWeaponTrailsEnabled(bool enabled);            // 0x00A676F0
    virtual void SetModelVisibleFlag();                           // 0x00A66980
    virtual void RequestModelLod(int lod, bool keep, bool async); // 0x00A66A40
    class AnimModelLods *weaponLods[2];                           // +0x230
    int weaponAttachIndex[2];                                     // +0x238
};

// Factory 0x00A61770 allocates 0x240; the constructor fills +0x230..+0x23F.
typedef char AnimBaseWield_size_must_be_0x240[sizeof(AnimBaseWield) == 0x240 ? 1 : -1];
