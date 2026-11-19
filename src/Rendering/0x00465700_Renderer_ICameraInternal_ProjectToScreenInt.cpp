extern int g_lastProjectedScreenX;
extern int g_lastProjectedScreenY;

namespace Renderer {
class ICameraInternal {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void ProjectToScreenInt(float* world, int* x, int* y, char* inFront);
    virtual void ProjectToScreen(float* world, float* x, float* y, char* inFront);
};
}

// FUNCTION: 0x00465700
void Renderer::ICameraInternal::ProjectToScreenInt(float* world, int* x, int* y, char* inFront)
{
    ProjectToScreen(world, (float*)&inFront, (float*)&world, inFront);
    *x = (int)*(float*)&inFront;
    *y = (int)*(float*)&world;
    g_lastProjectedScreenX = *x;
    g_lastProjectedScreenY = *y;
}
