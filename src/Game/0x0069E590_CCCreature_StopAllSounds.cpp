// Candidate for 0x0069E590 CCCreature::StopAllSounds.

class SoundEmitter {
public:
    void StopAllInstances();
    int pad[0x60 / 4];
};

class CCCreature {
public:
    int pad0[0x870 / 4];
    SoundEmitter soundEmitter;   // 0x870
    SoundEmitter soundEmitter2;  // 0x8D0
    void StopAllSounds();
};

// FUNCTION: 0x0069E590
void CCCreature::StopAllSounds()
{
    soundEmitter.StopAllInstances();
    soundEmitter2.StopAllInstances();
}
