#include "../../include/MinimapRenderOperation.h"

// From src/GUI/0x007C9840_MinimapRenderOperation_Execute.cpp
// FUNCTION: 0x007C9840
void MinimapRenderOperation::Execute()
{
    if (this->guiMap != 0) {
        this->guiMap->BeginMaskRender(false);
        this->guiMap->StampBrush((float*)&this->pad1[0x10 - 0x5]);
        this->guiMap->EndMaskRender();
    }
    this->pending = 0;
}

MinimapRenderOperation* CreateMinimapRenderOperationForVtable() { return new MinimapRenderOperation; }
