#include "GFxResource.h"  // verified class header (tools/adopt.py)


namespace GUI {
class ScaleformManager {
public:
    void GetMovieDef(GFxResource** out, void* name);
    void PreloadMovieDef(GFxResource* name);
};
}

// FUNCTION: 0x00514AF0
void GUI::ScaleformManager::PreloadMovieDef(GFxResource* name) {
    GetMovieDef(&name, name);
    if (name) {
        name->Release();
    }
}
