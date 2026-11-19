namespace EC {
namespace Cutscene {
class Actor;
}
}

class CClientExoApp;
extern CClientExoApp* g_clientExoApp;

namespace EC {
namespace Cutscene {
class Actor {
public:
    void* GetMappedCreature();
    void* GetAppearanceRecord();

    int pad0[0x1C0 / 4];
    unsigned int mappedCreatureId;
    int pad1[(0x1E0 - 0x1C4) / 4];
    void* assembledEntity;
    int pad2[(0x1F0 - 0x1E4) / 4];
    int appearance[0x1F0 / 4];
};
}
}

// FUNCTION: 0x007CE5A0
void* EC::Cutscene::Actor::GetAppearanceRecord()
{
    if (mappedCreatureId != 0xffffffff) {
        if (g_clientExoApp != 0) {
            void* creature = GetMappedCreature();
            if (creature != 0) {
                return *(void**)((char*)creature + 0x7b0);
            }
        }
    }
    else if (assembledEntity != 0) {
        return &appearance;
    }
    return 0;
}
