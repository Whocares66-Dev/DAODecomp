// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxASString.h"

// FUNCTION: 0x009808A0
void GASStringNode::ResolveLowercase_Impl()
{
    GFxString lower = GFxString(pData).ToLower();
    GASStringNode* node = pManager->CreateStringNode(lower.ToCStr());
    if (node != pManager->GetEmptyStringNode())
    {
        pLower = node;
        if (node != this)
            node->AddRef();
    }
}
