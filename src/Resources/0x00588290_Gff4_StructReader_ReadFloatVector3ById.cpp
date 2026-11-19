namespace Gff4 {
struct TemplateView { void* FindFieldById(unsigned int fieldId); };
struct StructReader {
    char pad0[0xC];
    void* dataPtr;
    TemplateView* GetTemplateView(void* out);
    void* ReadFloatVector3(void* outVector3, const void* valueRef, const float* defaultValue);
    void* ReadFloatVector3ById(void* outVector3, int fieldId, const float* defaultValue);
};
}

// FUNCTION: 0x00588290
void* Gff4::StructReader::ReadFloatVector3ById(void* outVector3, int fieldId, const float* defaultValue)
{
    struct B { int a, b, c, d; } buf;
    ReadFloatVector3(outVector3, GetTemplateView(&buf)->FindFieldById(fieldId), defaultValue);
    return outVector3;
}
