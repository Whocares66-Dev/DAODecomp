#pragma once
// GTextureImplNode: the renderer's texture, on the renderer's list of nodes
// (GRendererNode at +8); 0x1C bytes.
#include "gfx/GRenderer.h"
#include "GRendererNode.h"

class GTextureImplNode : public GTexture, public GRendererNode
{
  public:
    GTextureImplNode(GRendererNode *list); // 0x00A276F0
    virtual ~GTextureImplNode();           // 0x00A27930

    GRendererNode *pRendererList; // +0x10
    bool unk14;                   // +0x14
    int unk18;                    // +0x18
};
