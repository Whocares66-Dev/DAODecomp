// Candidate for 0x00694CB0 AnimationRequest::AnimationRequest. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class AnimationRequest {
public:
    AnimationRequest();
    unsigned int animId;   // +0x0
    int durationMs;        // +0x4
    float speed;           // +0x8
    int flag;              // +0xC
    int state;             // +0x10
    int counter;           // +0x14
};

// FUNCTION: 0x00694CB0
AnimationRequest::AnimationRequest()
{
    speed = 1.0f;
    state = 0;
    animId = 0;
    durationMs = 0;
    flag = 0;
    counter = 0;
}
