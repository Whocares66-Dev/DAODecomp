#include "Renderer/Renderer.h"
#include "PortraitRenderer.h"
#include "AnimBase.h"
#include "AnimModelLods.h"
#include "C2DASource.h"
#include "CAppearance.h"
#include "CRules.h"
#include "Graphics/ISceneInstance.h"
#include "PortraitProperties.h"

#define NOMINMAX

extern CRules* g_rules;

extern ECBase::ECString g_TagPaperdoll, g_TagPlayer;

static __forceinline const CAppearance& GetAppearance(const CCCreature* c) { return *c->appearance; }

static __forceinline ECBase::ECString* GetTag(CCCreature* c) { return &c->tagText; }

// FUNCTION: 0x007F3120
void PortraitRenderer::UpdateGraphicsObject()
{
    if (unk1C != 0)
        unk1C->SaveQueuedScreenshots();
}

// FUNCTION: 0x007F46E0
unsigned char PortraitRenderer::Render(char refreshClone, char placeCamera, char usePresetPortrait)
{
    if (!sourceCreature || !sourceCreature->GetAnimation() ||
        !sourceCreature->GetAnimation()->modelLods->currentModel || !sourceCreature->appearance)
        return 0;

    if (usePresetPortrait) {
        C2DASource* table = reinterpret_cast<C2DASource*>(g_rules->gdaStore->FindTable(7));
        ECBase::ECString name;
        if (table) {
            int count = table->vf14();
            for (int row = 1; row < count; ++row) {
                int value;
                if (table->GetIntByRowIndex(row, 0x52bea01, &value) == true &&
                    value == GetAppearance(sourceCreature).GetAppearanceType()) {
                    table->GetStringByRowIndex(row, 0x66b0206f, &name);
                    break;
                }
            }
        }
        if (name.size() > 0) {
            sourceCreature->portrait.Set(name);
            sourceCreature->portrait.NotifyObservers();
            return 1;
        }
    }

    Setup();
    if (*sourceCreature->portrait.Get() != &textureName) {
        sourceCreature->portrait.Set(textureName);
        sourceCreature->portrait.NotifyObservers();
    }
    if (refreshClone == 1) {
        RefreshClone(sourceCreature->appearance);
    } else {
        int animId = 0x2a5;
        if (sourceCreature->GetGender() == 2)
            animId = 0x2a6;
        creature.Play(animId, 0.0f, -1.0f, true);
        creature.GetAnimation()->SetAnimationTimeById(
            animId, sourceCreature->portraitProperties.Get()->expressionTime);
    }
    if (placeCamera == 1) {
        if (*GetTag(sourceCreature) == g_TagPaperdoll ||
            *GetTag(sourceCreature) == g_TagPlayer) {
            CCCreature* cameraCreature = sourceCreature;
            PlaceCamera(cameraCreature->portraitProperties.Get()->f58,
                cameraCreature->portraitProperties.Get()->f5c,
                cameraCreature->portraitProperties.Get()->f60,
                cameraCreature->portraitProperties.Get()->f68,
                (float)(cameraCreature->portraitProperties.Get()->f64 * -1.0),
                65505.0f, 65505.0f, 65505.0f);
        } else {
            PlaceCamera(65505.0f, 65505.0f, 65505.0f, 65505.0f,
                65505.0f, 65505.0f, 65505.0f, 65505.0f);
        }
    }
    unk18->drawOnce = 1;
    return 1;
}
