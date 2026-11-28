struct Vec3
{
    float x, y, z;
    void set(float a, float b, float c)
    {
        x = a;
        y = b;
        z = c;
    }
    void zero()
    {
        z = 0.0f;
        y = 0.0f;
        x = 0.0f;
    }
};
class NxJointDesc
{
  public:
    virtual ~NxJointDesc();
    int type;
    void *actor[2];
    Vec3 localNormal[2];
    Vec3 localAxis[2];
    Vec3 localAnchor[2];
    float maxForce, maxTorque, solverExtrapolationFactor;
    int useAccelerationSpring;
    void *userData;
    const char *name;
    int jointFlags;
    void setToDefault();
};
// FUNCTION: 0x008316D0
void NxJointDesc::setToDefault()
{
    for (int i = 0; i < 2; ++i)
    {
        actor[i] = 0;
        localAxis[i].set(0.0f, 0.0f, 1.0f);
        localNormal[i].set(1.0f, 0.0f, 0.0f);
        localAnchor[i].zero();
    }
    maxForce = 3.402823466e+38f;
    maxTorque = 3.402823466e+38f;
    solverExtrapolationFactor = 1.0f;
    useAccelerationSpring = 0;
    userData = 0;
    name = 0;
    jointFlags = 2;
}
