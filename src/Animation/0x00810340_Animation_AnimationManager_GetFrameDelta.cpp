namespace Animation {
class AnimationManager {
public:
    double GetFrameDelta(bool game);
    int pad0[0x80 / 4];
    double frameDelta80;
    double frameDelta88;
};
}

// FUNCTION: 0x00810340
double Animation::AnimationManager::GetFrameDelta(bool game)
{
    if (game)
        return frameDelta88;
    return frameDelta80;
}
