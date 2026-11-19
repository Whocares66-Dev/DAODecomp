class AnimBase;

namespace EC {
namespace Cutscene {
class Actor {
public:
    class Sub {
    public:
        virtual void vf0(int flag);
    };

    class Model {
    public:
        virtual void vf0();
        virtual void vf4();
        virtual void vf8();
        virtual void vfC();
        Sub sub;
    };

    void* GetModelHandle();
    void ResetModel();
    void ReleaseModelHandle();

    char pad0[0x162];
    bool movedThisStep;
    char pad1[0x1c0 - 0x163];
    unsigned int mappedCreatureId;
    char pad2[0x1e0 - 0x1c4];
    AnimBase* assembledEntity;
};
}
}

// FUNCTION: 0x007D0750
void EC::Cutscene::Actor::ReleaseModelHandle()
{
    if (mappedCreatureId != 0xffffffff || assembledEntity != 0) {
        void* h = GetModelHandle();
        if (h != 0) {
            Model* m = (Model*)((char*)h - 8);
            if (m != 0) {
                ResetModel();
                m->vfC();
                m->sub.vf0(0);
                movedThisStep = false;
            }
        }
    }
}
