// Candidate for 0x0053DCD0 GraphicsStructures::ObjectNodeEmitter::FadeIn. Check: python tools/daocheck.py <this file>

namespace GraphicsStructures {

class ObjectNodeEmitter {
public:
    int pad0[0x4f4 / 4];
    float distanceFade;
    float distanceFadeDirection;
    void FadeIn();
};

}

// FUNCTION: 0x0053DCD0
void GraphicsStructures::ObjectNodeEmitter::FadeIn()
{
    if (distanceFade < 1.0f) {
        distanceFadeDirection = 1.0f;
    }
}
