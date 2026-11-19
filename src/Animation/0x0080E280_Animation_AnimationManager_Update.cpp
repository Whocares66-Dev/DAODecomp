namespace Animation {
class AnimationManager {
public:
    void Update(double now);
    int pad0[0x68 / 4];
    double unk68;
    double time70;
    double time78;
    double frameDelta80;
    double frameDelta88;
    int pad1[1];
    unsigned char unk94;
    unsigned char unk95;
    unsigned char unk96;
    unsigned char unk97;
    double unk98;
};
}

// FUNCTION: 0x0080E280
void Animation::AnimationManager::Update(double now)
{
    double dt = now - this->unk68;
    if (!(dt < 0.10000000149011612)) {
        dt = 0.10000000149011612;
    }
    this->frameDelta80 = dt;
    this->frameDelta80 *= this->unk98;
    this->time70 += this->frameDelta80;
    if (this->unk94 != 0) {
        this->frameDelta88 = 0;
        this->unk68 = now;
        return;
    }
    this->frameDelta88 = this->frameDelta80;
    this->time78 += this->frameDelta80;
    this->unk68 = now;
}
