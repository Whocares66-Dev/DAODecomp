// Candidate for 0x007D0640 EC::Cutscene::Actor::GetModelHandle.

namespace EC {
namespace Cutscene {
class Actor {
public:
    void* GetEntity();
    void* GetModelHandle();

    int pad0[0x154 / 4];
    void* model;
};
}
}

// FUNCTION: 0x007D0640
void* EC::Cutscene::Actor::GetModelHandle()
{
    void* entity = GetEntity();
    if (entity != 0) {
        return *(void**)(*(int*)((char*)entity + 0x18) + 4);
    }
    return model;
}
