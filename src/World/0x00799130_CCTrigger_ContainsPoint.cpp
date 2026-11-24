#include "Math/Vector4f.h"
// Candidate for 0x00799130 CCTrigger::ContainsPoint.

#include <math.h>
#include "CCTrigger.h"



__forceinline float Abs(float v) { return (float)fabs(v); }

// FUNCTION: 0x00799130
int CCTrigger::ContainsPoint(const float* point)
{
    int crossings = 0;
    int i = 0;
    if (outlineCount > 0) {
        Math::Vector4f* vertices = points;
        do {
            unsigned a = outlineIndices[i];
            unsigned b = outlineIndices[i != outlineCount - 1 ? i + 1 : 0];
            if (points[b].x != points[a].x) {
                float slope = (points[b].y - points[a].y) / (points[b].x - points[a].x);
                float yAt = points[a].y - (points[a].x - point[0]) * slope;
                float px = point[0];
                if (yAt > point[1]) {
                    if (Abs(points[b].y - points[a].y) > Abs(points[b].x - points[a].x)) {
                        if (points[b].y > points[a].y) {
                            if (points[a].y <= yAt && points[b].y > yAt) ++crossings;
                        } else if (points[a].y > points[b].y) {
                            if (points[b].y < yAt && points[a].y >= yAt) ++crossings;
                        }
                    } else {
                        if (points[b].x > points[a].x) {
                            if (px >= points[a].x && points[b].x > px) ++crossings;
                        } else if (points[a].x > points[b].x) {
                            if (px > points[b].x && points[a].x >= px) ++crossings;
                        }
                    }
                }
            }
            if (points[b].x == point[0] && (points[b].y > point[1] || points[a].y >= point[1])) ++crossings;
            ++i;
        } while (i < outlineCount);
    }
    return crossings % 2 == 1;
}
