class FUN_00979080_Stand {
public:
    float f0, f1, f2, f3, f4, f5, f6, f7;
    void Init();
};
namespace GRenderer { class Cxform { public: Cxform(); }; }
void FUN_00979080_Stand::Init() {
    f0=1.0f; f2=1.0f; f4=1.0f; f6=1.0f;
    f1=0.0f; f3=0.0f; f5=0.0f; f7=0.0f;
}
// FUNCTION: 0x009791D0
GRenderer::Cxform::Cxform() {
    reinterpret_cast<FUN_00979080_Stand*>(this)->Init();
}
