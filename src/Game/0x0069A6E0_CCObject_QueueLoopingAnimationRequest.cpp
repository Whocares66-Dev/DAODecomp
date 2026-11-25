#include "CCObject.h"
#include "AnimationRequest.h"  // verified class header (tools/adopt.py)

namespace ECBase {
}


// FUNCTION: 0x0069A6E0
void CCObject::QueueLoopingAnimationRequest(unsigned int animId, int durationMs, float speed, int flag)
{
    IsAnimationLooping(animId);
    AnimationRequest* req = (AnimationRequest*)::operator new(sizeof(AnimationRequest));
    if (req)
        req = &req->AnimationRequest::AnimationRequest();
    else
        req = 0;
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
