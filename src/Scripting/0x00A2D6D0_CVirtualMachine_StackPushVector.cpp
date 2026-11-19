class CVirtualMachine
{
public:
    int StackPushFloat(float value);
    int StackPushVector(float* v);
};

// FUNCTION: 0x00A2D6D0
int CVirtualMachine::StackPushVector(float* v)
{
    float x = v[0];
    int r = StackPushFloat(x);
    if (r == 1) {
        float y = v[1];
        r = StackPushFloat(y);
        if (r == 1) {
            float z = v[2];
            r = StackPushFloat(z);
        }
    }
    return r;
}
