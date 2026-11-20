#include <math.h>
struct ScaleformObject {
    int pad[6];
    short angle;
    short distance;
    short outX;
    short outY;
    void FUN_0092A5D0();
};
// FUNCTION: 0x0092A5D0
void ScaleformObject::FUN_0092A5D0() {
    float angleRadians = (float)angle * 3.1415927410125732 / 1800.0;
    double distanceValue = (double)distance;
    outX = (short)(cos(angleRadians) * distanceValue);
    outY = (short)(sin(angleRadians) * distanceValue);
}
