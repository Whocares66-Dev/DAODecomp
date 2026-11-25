#include "GUI/FloatyPool.h"
#include "GUI/GUIFloatyLayer.h"
#include "Floaty.h"



// FUNCTION: 0x0063CDE0
void GUI::GUIFloatyLayer::ReleaseFloaty(void* floatyRef)
{
    Floaty* f = *(Floaty**)floatyRef;
    if (f != 0) {
        f->QueueDestroy();
        (*(Floaty**)floatyRef)->Init(false, 0, 0);
        Floaty* g = *(Floaty**)floatyRef;
        int kind = g->unk28;
        g->unk28 = 0;
        (*(Floaty**)floatyRef)->unk20 = 1;
        switch (kind) {
        case 1:
            s_statsFloatyPool.Release(floatyRef);
            return;
        case 2:
            s_messageFloatyPool.Release(floatyRef);
            return;
        case 3:
            s_iconFloatyPool.Release(floatyRef);
            return;
        case 4:
            s_actionBarFloatyPool.Release(floatyRef);
            return;
        case 5:
            s_offscreenIndicatorFloatyPool.Release(floatyRef);
            return;
        case 6:
            s_debugWorldSpaceTextFloatyPool.Release(floatyRef);
            return;
        }
    }
}
