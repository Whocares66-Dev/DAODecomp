namespace Renderer {
namespace ShadowMaps {

extern float s_unusedArgument;

class Partition {
public:
    void BuildFrustum(void* camera, float* value);
    void BuildLightSpaceHull();
    void BeginFrame(void* camera);

private:
    int pad0[0x67C / 4];
    unsigned int casterCount;
};

}
}

// FUNCTION: 0x00453710
void Renderer::ShadowMaps::Partition::BeginFrame(void* camera)
{
    BuildFrustum(camera, &s_unusedArgument);
    BuildLightSpaceHull();
    casterCount = 0;
}
