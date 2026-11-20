#include <math.h>

struct FUN_009CC770_this {
    float x;
    float y;
    float result;
    // Computes the 2D distance from this object's x/y to the supplied point.
    int FUN_009CC770(float* point);
};

// FUNCTION: 0x009CC770
int FUN_009CC770_this::FUN_009CC770(float* point) {
    float dx = point[0] - x;
    float dy = point[1] - y;
    result = (float)sqrt(dx * dx + dy * dy);
    return result > 9.999999747378752e-05;
}
