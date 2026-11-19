class CVirtualMachine
{
public:
    int StackPopFloat(float* out);
    void StackPopVector(float* v);
};

// FUNCTION: 0x00A2F460
void CVirtualMachine::StackPopVector(float* v)
{
    float value;
    if (StackPopFloat(&value) == 1) {
        v[2] = value;
        if (StackPopFloat(&value) == 1) {
            v[1] = value;
            if (StackPopFloat(&value) == 1) {
                v[0] = value;
            }
        }
    }
}
