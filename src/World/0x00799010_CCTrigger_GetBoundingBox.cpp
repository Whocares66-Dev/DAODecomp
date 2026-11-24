#include "Math/Vector4f.h"
#include "CCTrigger.h"
// Candidate for 0x00799010 CCTrigger::GetBoundingBox.



// FUNCTION: 0x00799010
void CCTrigger::GetBoundingBox(float* minX, float* minY, float* maxX, float* maxY)
{
    if (this->minX == this->maxX && this->minY == this->maxY) {
        Math::Vector4f* pVVar1 = this->points;
        this->minX = pVVar1->x;
        this->minY = pVVar1->y;
        this->maxX = pVVar1->x;
        this->maxY = pVVar1->y;
        Math::Vector4f* pVVar2;
        for (int i = 1; i < this->pointCount; ++i) {
            pVVar2 = pVVar1 + i;
            if (pVVar2->x < this->minX) {
                this->minX = pVVar2->x;
            }
            if (pVVar2->y < this->minY) {
                this->minY = pVVar2->y;
            }
            if (pVVar2->x > this->maxX) {
                this->maxX = pVVar2->x;
            }
            if (pVVar2->y > this->maxY) {
                this->maxY = pVVar2->y;
            }
        }
    }
    *minX = this->minX;
    *minY = this->minY;
    *maxX = this->maxX;
    *maxY = this->maxY;
}
