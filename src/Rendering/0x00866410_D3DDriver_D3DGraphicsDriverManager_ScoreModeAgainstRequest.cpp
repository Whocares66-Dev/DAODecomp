#include "D3DAdapterInfo.h"
#include "D3DDeviceInfo.h"
#include "D3DDeviceCombo.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include <windows.h>
#include <d3d9.h>
#include <stdlib.h>

#include "Graphics/GraphicsDriverManager.h"
#include "ECBase/ECDynArray.h"





struct Request {
    int deviceType;     // 0
    int adapter;        // 4
    D3DFORMAT backFmt;        // 8
    int flags;          // 0xc
    int width;          // 0x10
    int height;         // 0x14
    D3DFORMAT depthFmt;       // 0x18
    int pad1c;
    int msType;         // 0x20
    int msQuality;      // 0x24
    int pad28[2];
    int windowed;       // 0x30
    int pad34;
    unsigned vsync;     // 0x38
    int pad3c;
    int refresh;        // 0x40
};

namespace D3DDriver {

int GetFormatColorBits(int format);


}

// FUNCTION: 0x00866410
float D3DDriver::D3DGraphicsDriverManager::ScoreModeAgainstRequest(D3DDeviceCombo* a, int* request, D3DDISPLAYMODE* c)
{
    Request* b = (Request*)request;
    float score = 0.0f;
    if (a->AdapterOrdinal == b->deviceType) {
        score = score + 1000.0;
    }
    if (a->DeviceType == b->adapter) {
        score = score + 100.0;
    }
    if (a->DeviceType == 1) {
        score = score + 0.10000000149011612;
    }
    int win = a->Windowed;
    if (win == b->windowed) {
        score = score + 10.0;
    }
    int back = a->AdapterFormat;
    if (back == b->backFmt) {
        score = score + 1.0;
    } else {
        double f = 0.8999999761581421 - (float)abs(GetFormatColorBits(back) - GetFormatColorBits(b->backFmt)) * 0.20000000298023224;
        float r = f > 0.0 ? f : 0.0;
        score = r + score;
    }
    if (win == 0) {
        int fmt = c->Format;
        unsigned bits = GetFormatColorBits(fmt);
        bool ok;
        if (bits >= 8) {
            ok = back == fmt;
        } else {
            ok = back == 0x15;
        }
        if (ok) {
            score = score + 0.10000000149011612;
        }
    }
    if (((b->flags & 0x80) != 0 || (b->flags & 0x40) != 0) && (a->deviceInfo->Caps.DevCaps & 0x10000) != 0) {
        score = score + 1.0;
    }
    if ((a->deviceInfo->Caps.DevCaps & 0x10000) != 0) {
        score = score + 0.10000000149011612;
    }
    bool found = false;
    unsigned n = a->adapterInfo->displayModeList.size();
    unsigned i = 0;
    if (n > 0) {
        do {
            D3DDISPLAYMODE m = a->adapterInfo->displayModeList[i];
            if (m.Format == a->AdapterFormat && m.Width == b->width && m.Height == b->height) {
                found = true;
            }
            i++;
        } while (i < n);
        if (found) {
            score = score + 1.0;
        }
    }
    int depth = a->BackBufferFormat;
    if (depth == b->depthFmt) {
        score = score + 1.0;
    } else {
        double f = 0.8999999761581421 - (float)abs(GetFormatColorBits(depth) - GetFormatColorBits(b->depthFmt)) * 0.20000000298023224;
        float r = f > 0.0 ? f : 0.0;
        score = r + score;
    }
    if (depth == a->AdapterFormat) {
        score = score + 0.10000000149011612;
    }
    n = a->multiSampleTypeList.size();
    i = 0;
    if (n > 0) {
        do {
            D3DMULTISAMPLE_TYPE t = a->multiSampleTypeList[i];
            unsigned q = a->multiSampleQualityList[i];
            if (t == b->msType && q >= (unsigned)b->msQuality) {
                score = score + 1.0;
                break;
            }
            i++;
        } while (i < n);
    }
    if (((ECBase::ECDynArray<unsigned int>&)a->depthStencilFormatList).VectorContains(b->vsync)) {
        score = score + 1.0;
    }
    found = false;
    n = a->adapterInfo->displayModeList.size();
    i = 0;
    if (n > 0) {
        do {
            D3DDISPLAYMODE m = a->adapterInfo->displayModeList[i];
            if (m.Format == a->AdapterFormat && m.RefreshRate == (unsigned)b->refresh) {
                found = true;
            }
            i++;
        } while (i < n);
        if (found) {
            score = score + 1.0;
        }
    }
    return score;
}





