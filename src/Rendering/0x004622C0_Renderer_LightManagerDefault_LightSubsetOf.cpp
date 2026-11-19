namespace Renderer {
struct LightSubsetLayout {
    int pad0[0x128];
    int* subsets;
};

class LightManagerDefault {
public:
    int pad0[0x48];
    char pad1;
    bool useLightSubsets;
    short pad2;
    LightSubsetLayout* layout;
    void* LightSubsetOf(void* renderable);
};
}

// FUNCTION: 0x004622C0
void* Renderer::LightManagerDefault::LightSubsetOf(void* renderable)
{
    if (useLightSubsets) {
        LightSubsetLayout* l = layout;
        int id = ((int*)renderable)[10];
        if (l != 0 && id != -1) {
            return l->subsets + id * 2;
        }
    }
    return 0;
}
