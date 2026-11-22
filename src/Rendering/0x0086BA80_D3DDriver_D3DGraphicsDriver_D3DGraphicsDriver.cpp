#include <windows.h>
#include <string.h>
#include <new>
#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
// Keep the capabilities header's minimal owner view separate from the full driver layout below.
#define D3DGraphicsDriver D3DGraphicsDriverHeaderView
#include "D3DDriver/D3DGraphicsCapabilitiesDriver.h"  // verified class header (tools/adopt.py)
#undef D3DGraphicsDriver

void* operator_new(unsigned int size);

namespace std {
template<class T> class vector {
public:
    vector(unsigned int n);
    ~vector();
    void VectorClear(char c);
    int pad[4];
};
}

namespace ECBase { template<class T> class ECDynArray : public std::vector<T> { public: ECDynArray() : std::vector<T>(0) {} void Clear(bool); }; }

namespace Multithreading {

}

namespace Graphics { class GraphicsDriver { public: virtual ~GraphicsDriver(); }; }
namespace D3DDriver {
class D3DGraphicsDriver;
class D3DGraphicsDriverManager;

class D3DStateCache {
public:
    D3DStateCache();
    ~D3DStateCache();
    int pad[1];
};

class D3DGraphicsDriver : public Graphics::GraphicsDriver {
public:
    D3DGraphicsDriver(unsigned int* params, bool windowed, D3DGraphicsDriverManager* mgr, HWND hwnd);
    virtual ~D3DGraphicsDriver();
    void ClearStateValueTables() throw();
    void InitStateValueTables() throw();

    int renderStateValueTable[0x33];        // +0x4
    int samplerStateValueTable[11];         // +0xD0
    D3DGraphicsCapabilitiesDriver* capsDriver;  // +0xFC
    void* device;                           // +0x100
    unsigned int clearColor;                // +0x104
    unsigned int clearStencil;              // +0x108
    int maxAnisotropy;                      // +0x10C
    float clearDepth;                       // +0x110
    int pad114[(0x12c - 0x114) / 4];
    void* parameterCopy;                    // +0x12C
    bool windowed;                          // +0x130
    RECT windowedRect;                    // +0x134
    RECT fullscreenRect;                  // +0x144
    RECT unk154;                          // +0x154
    D3DGraphicsDriverManager* manager;      // +0x164
    HWND hwnd;                              // +0x168
    bool resetFailed;                       // +0x16C
    unsigned int windowStyle;               // +0x170
    ECBase::ECDynArray<unsigned int> resetables;   // +0x174
    Multithreading::Mutex resetablesMutex;  // +0x184
    unsigned int unsupportedFilterFlags;    // +0x1A4
    volatile unsigned int unsupportedFilterFlags2;   // +0x1A8
    D3DStateCache stateCache;               // +0x1AC
    int pad1B0[(0x735c - 0x1b0) / 4];
    bool inScene;                           // +0x735C
    int textureLoadWidth;                   // +0x7360
    int textureLoadHeight;                  // +0x7364
    float unk7368;                          // +0x7368
    void* umbraRenderer;                    // +0x736C
};
}

// FUNCTION: 0x0086BA80
D3DDriver::D3DGraphicsDriver::D3DGraphicsDriver(unsigned int* params, bool windowed, D3DDriver::D3DGraphicsDriverManager* mgr, HWND hwnd)
    : maxAnisotropy(1), windowed(windowed), manager(mgr), hwnd(hwnd), resetFailed(false), windowStyle(0),
      resetables(), resetablesMutex(true, 0), unsupportedFilterFlags(0), unsupportedFilterFlags2(0), stateCache()
{
    unk7368 = 1.0f;
    inScene = false;
    textureLoadWidth = -1;
    textureLoadHeight = -1;
    umbraRenderer = 0;
    resetables.Clear(false);
    parameterCopy = operator_new(0x48);
    memcpy(parameterCopy, params, 0x48);
    device = 0;
    RECT rc;
    GetClientRect(hwnd, &rc);
    windowedRect = rc;
    RECT rc2;
    GetWindowRect(hwnd, &rc2);
    unk154 = rc2;
    memset(&fullscreenRect, 0, sizeof(fullscreenRect));
    windowStyle = GetWindowLongW(hwnd, -16);
    RECT bounds; bounds.left = 0; bounds.top = 0; bounds.bottom = params[5]; bounds.right = params[4];
    fullscreenRect = bounds;
    capsDriver = new D3DGraphicsCapabilitiesDriver(reinterpret_cast<D3DGraphicsDriverHeaderView*>(this));
    ClearStateValueTables();
    InitStateValueTables();
}
