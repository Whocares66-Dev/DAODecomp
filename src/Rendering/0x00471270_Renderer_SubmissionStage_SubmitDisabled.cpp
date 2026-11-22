void __cdecl _invalid_parameter_noinfo();
class RenderItem { public: virtual void vf00(); virtual void vf04(void*); virtual void vf08(void*); };
namespace std {
template<class T> class vector {
public:
    int pad;
    T* first; T* last; T* end;
    __forceinline unsigned size() const { if (first == 0) return 0; else return last - first; }
    __forceinline T* data() {
        T* p = first;
        if (!p || (unsigned)(last - p) <= 0) return 0;
        if (p > last) _invalid_parameter_noinfo();
        if (p >= last) _invalid_parameter_noinfo();
        return p;
    }
};
}
namespace Renderer {
class SubmissionStage {
public:
    char pad0[0x10];
    std::vector<void*> items10;
    std::vector<RenderItem*> items20;
    std::vector<RenderItem*> items30;
    std::vector<RenderItem*> items40;
    void SubmitDisabled();
};
}
// FUNCTION: 0x00471270
void Renderer::SubmissionStage::SubmitDisabled() {
    unsigned n24 = items20.size();
    unsigned n44 = items40.size();
    unsigned n14 = items10.size();
    RenderItem** b24 = items20.data();
    RenderItem** b44 = items40.data();
    RenderItem** b34 = items30.data();
    void** b14 = items10.data();
    for (unsigned i=0; i<n24; ++i) b24[i]->vf04(&items10);
    for (unsigned i=0; i<n14; ++i) {
        void* v = b14[i];
        for (unsigned j=0; j<n44; ++j) b44[j]->vf08(v);
    }
    unsigned n34 = items30.size();
    for (unsigned i=0; i<n34; ++i) b34[i]->vf04(&items10);
}

