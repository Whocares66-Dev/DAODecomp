namespace GraphicsStructures {
class ObjectNode {
public:
    int GetExportValue(int, int);
};
}

namespace GraphicsStructures {
class ObjectNodeLight {
public:
    int GetExportValue(int a0, int a1);
};
}
// FUNCTION: 0x0053C860
int GraphicsStructures::ObjectNodeLight::GetExportValue(int a0, int a1)
{
    return ((GraphicsStructures::ObjectNode*)this)->GetExportValue(a0, a1);
}
