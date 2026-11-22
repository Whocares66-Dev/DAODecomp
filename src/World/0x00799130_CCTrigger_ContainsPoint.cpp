// Candidate for 0x00799130 CCTrigger::ContainsPoint.

#include <math.h>

namespace Math {
class Vector4f {
public:
    float x;
    float y;
    float z;
    float w;
};
}

class CCTrigger {
public:
    virtual ~CCTrigger();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void vfF8();
    virtual void vfFC();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
    virtual void vf10C();
    virtual void vf110();
    virtual void vf114();
    virtual void vf118();
    virtual void vf11C();
    virtual void vf120();
    virtual void vf124();
    virtual void vf128();
    virtual void vf12C();
    virtual void vf130();
    virtual void vf134();
    virtual void vf138();
    virtual void vf13C();
    virtual void vf140();
    virtual void vf144();
    virtual void vf148();
    virtual void vf14C();
    virtual void vf150();
    virtual void vf154();
    virtual void vf158();
    virtual void vf15C();
    virtual void vf160();
    virtual void vf164();
    virtual void vf168();
    virtual void vf16C();
    virtual void vf170();
    virtual void vf174();
    virtual void vf178();
    virtual void vf17C();
    virtual int ContainsPoint(const float* point);
    virtual void vf184();
    virtual void vf188();
    virtual void vf18C();
    virtual void vf190();
    virtual void vf194();
    virtual void vf198();
    virtual void vf19C();
    virtual void vf1A0();
    virtual void vf1A4();
    virtual void vf1A8();
    virtual void vf1AC();
    virtual void vf1B0();
    virtual void vf1B4();
    virtual void vf1B8();
    virtual void vf1BC();
    virtual void vf1C0();
    virtual void vf1C4();
    virtual void vf1C8();
    virtual int vf1CC();
    virtual void vf1D0();
    virtual void vf1D4();
    virtual void vf1D8();
    virtual void vf1DC();
    virtual void vf1E0();
    virtual void OnEnter(bool controlled);
    virtual void OnExit(bool controlled);
    int pad0[(0x48C - 4) / 4];
    int pointCount;
    Math::Vector4f* points;
    int outlineCount;
    unsigned int* outlineIndices;
};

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
