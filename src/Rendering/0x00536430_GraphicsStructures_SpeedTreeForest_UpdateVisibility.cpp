// Candidate for 0x00536430 GraphicsStructures::SpeedTreeForest::UpdateVisibility.

struct SpeedTreeCuller {
    virtual void vf00(int camera);
    virtual void vf04();
};

extern int g_speedTreeCamera;
extern unsigned char g_shadowPartitionActive;

namespace GraphicsStructures {
class SpeedTreeForest {
public:
    void UpdateVisibility();
    bool Cull(SpeedTreeCuller* culler);
    int pad0[0x48 / 4];
    unsigned int drawFlags;
    int pad1[(0x100 - 0x4C) / 4];
    SpeedTreeCuller* culler;
};
}

// FUNCTION: 0x00536430
void GraphicsStructures::SpeedTreeForest::UpdateVisibility()
{
    static SpeedTreeCuller* s_shadowCuller;
    int camera = g_speedTreeCamera;
    this->drawFlags &= ~4u;
    unsigned int flags = this->drawFlags;
    if (camera != 0) {
        SpeedTreeCuller* c = this->culler;
        if (g_shadowPartitionActive != 0)
            c = s_shadowCuller;
        if (c != 0 && (flags & 2) == 0) {
            c->vf00(camera);
            if (this->Cull(c))
                this->drawFlags |= 4;
            this->culler->vf04();
            return;
        }
        this->drawFlags = flags | 4;
    }
}
