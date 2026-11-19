namespace GraphicsStructures {

class CSpeedTreeWind {
public:
    class WindInstance;
    char pad0[0xD0];
    WindInstance** windInstances;
    unsigned int windInstanceCount;
    void Advance(float time, void* cameraDirection, bool a, bool b);
};

class CSpeedTreeWind::WindInstance {
public:
    void Advance(float time, void* cameraDirection, bool a, bool b);
};
}

extern char DAT_00C4C0E4;

// FUNCTION: 0x00A57270
void GraphicsStructures::CSpeedTreeWind::Advance(float time, void* cameraDirection, bool a, bool b)
{
    unsigned int count = windInstanceCount;
    unsigned int i = 0;
    if (count > 0) {
        do {
            WindInstance** slot = (i >= windInstanceCount) ? (WindInstance**)&DAT_00C4C0E4 : windInstances + i;
            WindInstance* w = *slot;
            if (w != 0) {
                w->Advance(time, cameraDirection, a, b);
            }
            ++i;
        } while (i < count);
    }
}
