// Candidate for 0x007CDD10 EC::Cutscene::Actor::GetMappedCreature.

class CClientExoApp {
public:
    void* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

namespace EC {
namespace Cutscene {
class Actor {
public:
    void* GetMappedCreature();

    int pad0[0x1C0 / 4];
    unsigned int mappedCreatureId;
};
}
}

// FUNCTION: 0x007CDD10
void* EC::Cutscene::Actor::GetMappedCreature()
{
    if (mappedCreatureId != 0xffffffff && g_clientExoApp != 0) {
        return g_clientExoApp->GetCreatureById(mappedCreatureId);
    }
    return 0;
}
