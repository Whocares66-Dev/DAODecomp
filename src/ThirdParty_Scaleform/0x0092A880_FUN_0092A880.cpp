#include <math.h>
struct ScaleformObject {
    struct Target { void Refresh(); };
    int pad[0x48];
    Target target;
    int pad124[5];
    short angle;
    void SetAngle(float angle);
};
// FUNCTION: 0x0092A880
void ScaleformObject::SetAngle(float angle)
{
    float wrapped = (float)fmod((double)angle, 360.0);
    int scaled = (int)(wrapped * 10.0);
    this->angle = (short)scaled;
    target.Refresh();
}
