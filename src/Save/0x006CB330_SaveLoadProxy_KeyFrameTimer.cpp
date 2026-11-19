class SaveLoadProxy {
public:
    char pad0[0x16c];
    float keyFrameSeconds;
    unsigned char KeyFrameTimer(float dt);
};

// FUNCTION: 0x006CB330
unsigned char SaveLoadProxy::KeyFrameTimer(float dt)
{
    unsigned char r = 0;
    keyFrameSeconds = keyFrameSeconds + dt;
    if (keyFrameSeconds > 0.5f) {
        keyFrameSeconds = 0;
        r = 1;
    }
    return r;
}
