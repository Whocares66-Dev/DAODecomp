namespace GraphicsStructures {
namespace ObjectNodeLight {
int GetExportValue();
}
}

namespace GraphicsStructures {
class ObjectNodeLightProbe {
public:
    static int GetExportValue();
};
}
// FUNCTION: 0x0053C920
int GraphicsStructures::ObjectNodeLightProbe::GetExportValue()
{
    return GraphicsStructures::ObjectNodeLight::GetExportValue();
}
