// Candidate for 0x0053DCB0 GraphicsStructures::ObjectNodeEmitter::FadeOut.

namespace GraphicsStructures {

class ObjectNodeEmitter {
public:
    int pad0[0x4f4 / 4];
    float distanceFade;
    float distanceFadeDirection;
    void FadeOut();
};

}

// FUNCTION: 0x0053DCB0
void GraphicsStructures::ObjectNodeEmitter::FadeOut()
{
    if (distanceFade > 0.0f) {
        distanceFadeDirection = -1.0f;
    }
}
