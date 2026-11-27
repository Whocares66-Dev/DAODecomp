#include "CAppearance.h"
#include "CRules.h"
#include "AnimBaseWield.h"
#include "TintBlock.h"

bool __cdecl LoadWeaponAndApplyTint(void *animBase, void *a2, void *tint,
                                    int slot, void *a5, void *a6);
extern CRules *g_rules;
namespace Items {
ECBase::ECString __cdecl GetVariationModelName(int baseItem, int variation);
}

// FUNCTION: 0x006A1350
bool AttachWeaponPart(AnimBaseWield *animation, CAppearance *appearance,
                      unsigned char slot, unsigned char attachment) {
  bool attached = false;
  if (animation != 0 && (animation->flags & 2) != 0 && appearance != 0) {
    unsigned char gender = appearance->gender;
    unsigned short appearanceType = appearance->appearanceType;
    unsigned int primaryItem = appearance->GetSlotBaseItem(0);
    unsigned int slotItem = appearance->GetSlotBaseItem(slot);
    attached = animation->AttachWeaponToNode(slot, attachment, appearanceType,
                                             gender, primaryItem, slotItem);
  }
  return attached;
}

// FUNCTION: 0x006A6940
bool EquipWeaponModel(unsigned int slot, CAppearance *app, AnimBaseWield *wield,
                      volatile unsigned int p4) {
  ECBase::ECString name;
  typedef ECBase::ECString (*VariationName)(unsigned short, unsigned char);
  VariationName lookup =
      reinterpret_cast<VariationName>(&Items::GetVariationModelName);
  name = lookup(app->GetSlotBaseItem((unsigned char)slot),
                app->GetSlotVariation((unsigned char)slot));
  if (name.size() != 0) {
    ECBase::ECString::Format(&name, (unsigned short *)L"%s%s", L"w_",
                             name.c_str());
  }
  TintBlock tint;
  app->LoadSlotTints(&tint, slot);
  bool ok =
      LoadWeaponAndApplyTint(wield, &name, &tint, slot, (void *)p4, (void *)1);
  if (!ok) {
    return false;
  }
  AnimBaseWield::ApplyHeraldry(wield, slot,
                               app->GetSlotHeraldry((unsigned char)slot));
  int c1 = -1;
  int c2 = -1;
  if (g_rules->GetInt(6, app->GetSlotBaseItem((unsigned char)slot), 0x7083f7d4,
                      &c1)) {
    if (g_rules->GetInt(6, app->GetSlotBaseItem((unsigned char)slot),
                        0xa4c2c80b, &c2)) {
      unsigned char part =
          ((unsigned char)slot == 3) ? (unsigned char)c1 : (unsigned char)c2;
      if (!AttachWeaponPart(wield, app, (unsigned char)slot, part)) {
        return false;
      }
    }
  }
  return true;
}
