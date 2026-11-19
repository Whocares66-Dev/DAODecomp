namespace Renderer {

class LightList {
public:
    int pad0[6];
    void ChooseFor(float* place, float radius, void* state, int a, int b, int c, int d, int e, int f);
};

class LightManagerDefault {
public:
    int pad0[3];
    LightList levelDynamic;
    LightList levelStatic;
    LightList probes;
    LightList ambient;
    LightList figureStatic;
    LightList figureDynamic;
    void ChooseForPoint(float* place, float radius, void* state, unsigned char mask);
};

}

// FUNCTION: 0x00464200
void Renderer::LightManagerDefault::ChooseForPoint(float* place, float radius, void* state, unsigned char mask)
{
    if (mask & 1) {
        levelDynamic.ChooseFor(place, radius, state, 0, 1, -1, -1, 0xff, 0);
    }
    if (mask & 2) {
        ambient.ChooseFor(place, radius, (char*)state + 0x30, 0, 0, -1, -1, 0xff, 0);
    }
    if (mask & 4) {
        levelStatic.ChooseFor(place, radius, (char*)state + 0x10, 0, 0, -1, -1, 0xff, 0);
    }
    if (mask & 8) {
        probes.ChooseFor(place, radius, (char*)state + 0x20, 0, 0, -1, -1, 0xff, 0);
    }
    if (mask & 0x10) {
        figureStatic.ChooseFor(place, radius, (char*)state + 0x10, 0, 0, -1, -1, 0xff, 0);
    }
    if (mask & 0x20) {
        figureDynamic.ChooseFor(place, radius, state, 0, 0, -1, -1, 0xff, 0);
    }
}
