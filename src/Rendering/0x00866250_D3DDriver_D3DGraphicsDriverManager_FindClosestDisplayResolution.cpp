#include "D3DAdapterInfo.h"
#include "D3DDeviceCombo.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include <d3d9.h>
#include <stdlib.h>

#include "Graphics/GraphicsDriverManager.h"
#include "ECBase/ECDynArray.h"





namespace D3DDriver {


// FUNCTION: 0x00866250
bool D3DGraphicsDriverManager::FindClosestDisplayResolution(D3DDeviceCombo* combo, D3DDISPLAYMODE wanted, D3DDISPLAYMODE* out)
{
    D3DDISPLAYMODE best;
    ZeroMemory(&best, sizeof(best));
    ECBase::ECDynArray<D3DDISPLAYMODE>* v = &combo->adapterInfo->displayModeList;
    int bestDist = 100000;
    unsigned int count = v->size();
    unsigned int i = 0;
    if (count > 0) {
        do {
            D3DDISPLAYMODE* e = &(*v)[i];
            D3DDISPLAYMODE cur = *e;
            if (cur.Format == combo->AdapterFormat) {
                int d = abs((int)cur.Width - (int)wanted.Width) + abs((int)cur.Height - (int)wanted.Height);
                if (d < bestDist) {
                    best = *e;
                    bestDist = d;
                    if (d == 0) break;
                }
            }
            ++i;
        } while (i < (unsigned int)count);
    }
    if (best.Width == 0) {
        *out = wanted;
        return false;
    }
    *out = best;
    return true;
}

}

