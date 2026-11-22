extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    static T s_default;
    __forceinline unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    __forceinline T& operator[](unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline T& AtOrDefault(unsigned i) { if (i < size()) return (*this)[i]; return s_default; }
};
}
namespace Renderer {
class FrameBufferEffect {
public:
    virtual ~FrameBufferEffect();
    void ReleaseRequirements();
    void SetEnabled(bool enabled);
    void UpdateDependencies(unsigned flags);
private:
    unsigned char enabled;
    int pad8[(0x60 - 8) / 4];
    std::vector<FrameBufferEffect*> dependents;
    std::vector<FrameBufferEffect*> requirements;
};
}
// FUNCTION: 0x0045FAE0
void Renderer::FrameBufferEffect::ReleaseRequirements() {
    unsigned count = requirements.size();
    for (unsigned i = 0; i < count; ++i) {
        FrameBufferEffect* req = requirements.AtOrDefault(i);
        unsigned dcount = req->dependents.size();
        unsigned j = 0;
        unsigned char any = 0;
        do {
            if (j < dcount) {
                FrameBufferEffect* d = req->dependents.AtOrDefault(j);
                if (d != this) any |= d->enabled;
                ++j;
            } else {
                break;
            }
        } while (!any);
        if (!any) {
            req->SetEnabled(false);
            req->UpdateDependencies(2);
        }
    }
}
