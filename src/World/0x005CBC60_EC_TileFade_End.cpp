// Candidate for 0x005CBC60 EC::TileFade::End

namespace EC {
class TileFade {
public:
    static int s_activeCount;
    void End();
    bool active;
};
}

// FUNCTION: 0x005CBC60
void EC::TileFade::End()
{
    if (active) {
        active = false;
        --s_activeCount;
    }
}
