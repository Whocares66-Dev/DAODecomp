class SoundDuck {
public:
    char pad0[0x1c];
    float gain;
    float pitch;
    float attack;
    float hold;
    float release;
    int unk30;
    float time;
    float gainNow;
    float pitchNow;
    int state;
    unsigned char eventStopped;
    bool Update(float dt);
};

// FUNCTION: 0x005B6270
bool SoundDuck::Update(float dt)
{
    switch (state) {
    case 3:
        time += dt;
        gainNow = gain + ((1.0f - gain) * time) / release;
        pitchNow = (1.0f - time / attack) * pitch;
        if (time > release) {
            state = 4;
            gainNow = 1.0f;
            pitchNow = 0.0f;
            return true;
        }
        break;
    case 2:
        if (eventStopped != 0) {
            time += dt;
            if (hold <= time) {
                state = 3;
                time = 0.0f;
                return false;
            }
        }
        break;
    case 1:
        time += dt;
        gainNow = 1.0f - ((1.0f - gain) * time) / attack;
        pitchNow = (time * pitch) / attack;
        if (time > attack) {
            state = 2;
            gainNow = gain;
            pitchNow = pitch;
            time = 0.0f;
        }
        break;
    }
    return false;
}
