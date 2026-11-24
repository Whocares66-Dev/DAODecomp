#include "Animation/AnimationManager.h"

// FUNCTION: 0x0080E280
void Animation::AnimationManager::Update(double now)
{
    double dt = now - this->lastTime;
    if (!(dt < 0.10000000149011612)) {
        dt = 0.10000000149011612;
    }
    this->frameDelta80 = dt;
    this->frameDelta80 *= this->timeScale;
    this->time70 += this->frameDelta80;
    if (this->paused != 0) {
        this->frameDelta88 = 0;
        this->lastTime = now;
        return;
    }
    this->frameDelta88 = this->frameDelta80;
    this->time78 += this->frameDelta80;
    this->lastTime = now;
}
