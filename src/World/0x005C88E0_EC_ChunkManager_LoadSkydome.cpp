namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int pad[7];
};
}

extern wchar_t g_emptyString[];

namespace Graphics {
class ISceneInstance {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6C();
    virtual void vf70(); virtual void vf74(); virtual void vf78(); virtual void vf7C();
    virtual void vf80(); virtual void vf84(); virtual void vf88(); virtual void vf8C();
    virtual void vf90(); virtual void vf94(); virtual void vf98();
    virtual void vf9C(unsigned int flags);
    void AddObject(void* obj, int flag);
};
}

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
    Graphics::ISceneInstance* scene538;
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
            scene538 = (Graphics::ISceneInstance*)GraphicsStructures::GraphicsStructuresManager::Get()->Create(self10, &name, -1, -1, 0, g_emptyString, g_emptyString);
        }
        if (scene538 != 0) {
            scene538->vf9C(0x1000);
            scene4E0->AddObject(scene538, 1);
        }
    }
}
