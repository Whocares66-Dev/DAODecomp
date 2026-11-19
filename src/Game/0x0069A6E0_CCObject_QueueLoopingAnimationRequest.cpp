void* operator_new(unsigned int size);

namespace ECBase {
template<class T> class ECDynArray {
public:
    int pad[4];
    void push_back(const T& value);
};
}

class AnimationRequest {
public:
    AnimationRequest() throw();
    int animId;
    int durationMs;
    float speed;
    int flag;
    int state;
    int pad;
};

class CCObject {
public:
    int pad0[0x5E];
    ECBase::ECDynArray<AnimationRequest*> animationRequestsLooping;
    unsigned char IsAnimationLooping(int animId);
    void QueueLoopingAnimationRequest(unsigned int animId, int durationMs, float speed, int flag);
};

// FUNCTION: 0x0069A6E0
void CCObject::QueueLoopingAnimationRequest(unsigned int animId, int durationMs, float speed, int flag)
{
    IsAnimationLooping(animId);
    AnimationRequest* req = new AnimationRequest;
    float* sp = &req->speed;
    req->animId = animId;
    int* dp = &req->durationMs;
    *dp = durationMs;
    *sp = speed;
    req->flag = flag;
    AnimationRequest* item = req;
    req->state = 0;
    animationRequestsLooping.push_back(item);
}
