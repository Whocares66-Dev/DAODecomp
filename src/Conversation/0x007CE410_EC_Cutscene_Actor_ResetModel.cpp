// Candidate for 0x007CE410 EC::Cutscene::Actor::ResetModel.

class CClientExoApp;
extern CClientExoApp* g_clientExoApp;

namespace EC {
namespace Cutscene {
class Actor {
public:
    void ResetModel();
    void* GetMappedCreature();

    char pad0[0x154];
    void* model;
    char pad1[0x1C0 - 0x158];
    unsigned int mappedCreatureId;
    char pad2[0x1E0 - 0x1C4];
    void* assembledEntity;
};
}
}

// FUNCTION: 0x007CE410
void EC::Cutscene::Actor::ResetModel()
{
    if (mappedCreatureId != 0xffffffff) {
        if (g_clientExoApp != 0) {
            void* creature = GetMappedCreature();
            if (creature != 0) {
                void* sub = (char*)creature + 0x70;
                void* obj = ((void* (__thiscall*)(void*))(*(void***)sub)[24])(sub);
                ((void (__thiscall*)(void*))(*(void***)obj)[32])(obj);
                return;
            }
        }
    } else {
        if (model != 0) {
            ((void (__thiscall*)(void*, int))(*(void***)model)[39])(model, 0x20);
            ((void (__thiscall*)(void*, int))(*(void***)model)[76])(model, 1);
        } else if (assembledEntity != 0) {
            ((void (__thiscall*)(void*))(*(void***)assembledEntity)[32])(assembledEntity);
            return;
        }
    }
}
