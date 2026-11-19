namespace GraphicsStructures {
class ExportValue {
public:
    float value;
    int pad0[3];
    float* target;
    unsigned int valueType;
    void Set(float* source);
};
}

// FUNCTION: 0x005657D0
void GraphicsStructures::ExportValue::Set(float* source)
{
    target = source;
    value = *source;
}
