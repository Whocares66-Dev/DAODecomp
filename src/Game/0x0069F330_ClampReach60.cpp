// FUNCTION: 0x0069F330
extern float DAT_00adef18;
float __stdcall ClampReach60(float value)
{
    double d;
    if (!(value < 60.0))
        d = DAT_00adef18;
    else
        d = value;
    return (float)d;
}
