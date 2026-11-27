#include "CCCreature.h"
#include "AnimBase.h"
#include "CAppearance.h"
#include "AppearanceCache.h"
#include "CCCreatureStats.h"
#include "CRules.h"
#include "LookAt.h"

extern AppearanceCache g_appearanceCache;
extern CRules* g_rules;
using ECBase::ECString;
template<> void ECBase::PoolString::resize(ECBase::PoolString::size_type);
template<> unsigned int std::vector<int>::size() const;

static __forceinline unsigned AppearanceType(CAppearance* appearance) { return appearance->appearanceType; }

static __forceinline AppearanceCache::AppearanceEntry* AppearanceRow(CAppearance* appearance)
{
    return static_cast<AppearanceCache::AppearanceEntry*>(g_appearanceCache.GetEntry(AppearanceType(appearance)));
}

static __forceinline void Replay(CCCreature* creature, int clip) { creature->Play(clip, 1.0f, 2.5f, 1); }

// FUNCTION: 0x006A7F30
void CCCreature::SetCombatTrees(int on)
{
    AnimBase* anim = GetAnimation();
    movementController.SetCombatSpeed(on != 0);
    SetBodyOverlayWeightSlot0(3.0f);
    SetBodyOverlayWeightSlot1(3.0f);
    LookAt* look = GetLookAt();
    look->followBody = 0;
    if (on == 0) {
        look->followEyes = 1;
        look->followHead = 1;
    } else {
        look->followEyes = 0;
        look->followHead = 0;
    }
    ECString normal(reinterpret_cast<const ECString&>(AppearanceRow(appearance)->s0C));
    ECString combat(reinterpret_cast<const ECString&>(AppearanceRow(appearance)->s28));
    std::wstring& overlay = AppearanceRow(appearance)->s7C;
    if (!normal.empty() && !combat.empty()) {
        if (normal.EndsWithNoCase(L".anb", 4))
            normal.resize(normal.size() - 4);
        if (combat.EndsWithNoCase(L".anb", 4))
            combat.resize(combat.size() - 4);
        int clip = anim->currentAnimId;
        ECString* name = static_cast<ECString*>(anim->GetClipRootTreeName(clip));
        ECString before(name ? *name : ECString(L""));
        if (!on) {
            anim->SwapTreesIfOutOfOrder(&normal, &combat);
            anim->SetBlendTreePriority(&normal, 0);
            if (overlay.size() > 0)
                anim->SetBlendTreePriority(&overlay, 0);
        } else {
            anim->SwapTreesIfOutOfOrder(&combat, &normal);
            if (overlay.size() > 0)
                anim->SetBlendTreePriority(&overlay, 0x7fffffff);
            ECString tree;
            CCCreatureStats* creatureStats = stats.Get();
            ECBase::ECDynArray<int>* abilities = &creatureStats->activeModalAbilities;
            for (unsigned i = 0; i < abilities->size(); ++i) {
                g_rules->GetString(1, (*abilities)[i], 0x70f463fa, &tree);
                if (!tree.empty())
                    anim->SetBlendTreePriority(&tree, 0);
            }
        }
        name = static_cast<ECString*>(anim->GetClipRootTreeName(clip));
        ECString after(name ? *name : ECString(L""));
        if (!before.EqualsNoCase(after))
            Replay(this, anim->currentAnimId);
    }
}
