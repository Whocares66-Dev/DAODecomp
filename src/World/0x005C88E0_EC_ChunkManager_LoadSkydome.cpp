// Supplement the scene header's partial string declaration with its constructor.
#define wstring() wstring(); wstring(const wchar_t*)
#include "Graphics/ISceneInstance.h"  // verified class header (tools/adopt.py)
#undef wstring
extern wchar_t g_emptyString[];

namespace GraphicsStructures {
class GraphicsStructuresManager {
public:
    virtual void vf00(); virtual void vf04();
    virtual void* Create(void* self, std::wstring* name, int a, int b, int c, const wchar_t* d, const wchar_t* e);
    static GraphicsStructuresManager* Get();
};
}

namespace EC {
class ChunkManager {
public:
    char pad0[0x10];
    int field10;
    char pad1[0x24 - 0x14];
    int field24;
    char pad2[0x4E0 - 0x28];
    Graphics::ISceneInstance* scene4E0;
    char pad3[0x538 - 0x4E4];
    Graphics::IBaseObject* scene538;
    void LoadSkydome();
};
}

// FUNCTION: 0x005C88E0
void EC::ChunkManager::LoadSkydome()
{
    if (scene538 == 0) {
        void* self10 = &field10;
        if (field24 == 0) return;
        {
            std::wstring name(L"Skydome");
            scene538 = (Graphics::IBaseObject*)GraphicsStructures::GraphicsStructuresManager::Get()->Create(self10, &name, -1, -1, 0, g_emptyString, g_emptyString);
        }
        if (scene538 != 0) {
            scene538->SetFlagBits(0x1000);
            scene4E0->AddObject(scene538, 1);
        }
    }
}
