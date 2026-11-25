#include "Graphics/IRenderableNode.h"
#include "Graphics/IBaseObject.h"
#include "AnimModelLods.h"
#include "AnimBase.h"
#include "CAppearance.h"
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
// The executable passes the left operand in ECX and the numeric suffix on the stack.
struct NumberedNameOperand {
    ECBase::ECString FUN_004C3510(long value) const;
};

Graphics::IRenderableNode* FindEquipmentPartNode(CAppearance* app, AnimBase* model, unsigned char part);  // 0x006A1090

// The node's hidden bit (0x400 of its flags), synced to Umbra when it changes.
static __forceinline void SetNodeHidden(Graphics::IRenderableNode* node, bool hidden)
{
    unsigned int oldFlags = node->flags;
    if (hidden) node->flags |= 0x400;
    else node->flags &= ~0x400;
    if (node->flags != oldFlags) node->SyncUmbraProperties(oldFlags);
}

// FUNCTION: 0x006A6B90
void CAppearance::UpdateHeadPartVisibility(void* appearance, void* model)
{
    if (appearance != 0 && model != 0) {
        Graphics::IBaseObject* holderModel = ((AnimBase*)model)->modelLods->currentModel;
        if (holderModel != 0) {
            unsigned char decap = ((CAppearance*)appearance)->decapitated;
            unsigned char part = 0;
            for (; part < 6; ++part) {
                ECBase::ECString name;
                ((CAppearance*)appearance)->HeadPartName(&name, part);
                if (name.size() == 0) continue;
                {
                    int i;
                    for (i = 1; i < 10; ++i) {
                        ECBase::ECString key = reinterpret_cast<const NumberedNameOperand&>(name.Left(name.size() - 1)).FUN_004C3510(i);
                        Graphics::IRenderableNode* node = holderModel->FindRenderableNodeByName(&key);
                        if (node == 0) {
                            break;
                        }
                        if (decap == 1) {
                            if (part == 4) SetNodeHidden(node, false);
                            else SetNodeHidden(node, true);
                        } else {
                            if (part == 4) SetNodeHidden(node, true);
                            else SetNodeHidden(node, false);
                        }
                    }
                }
            }

            Graphics::IRenderableNode* n = FindEquipmentPartNode((CAppearance*)appearance, (AnimBase*)model, 5);
            if (n != 0) {
                if (decap == 1) SetNodeHidden(n, true);
                else SetNodeHidden(n, false);
            }
        }
    }
}
