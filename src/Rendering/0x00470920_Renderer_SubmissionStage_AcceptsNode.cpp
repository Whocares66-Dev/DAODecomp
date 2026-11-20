void __cdecl _invalid_parameter_noinfo();

class RenderItem {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual int vf18();
};

class AffinityDirective {
public:
    virtual void vf00();
    virtual bool vf04(void* item);
};

namespace Renderer {
    class SubmissionStage {
    public:
        char pad0[4];
        AffinityDirective** begin4;
        AffinityDirective** end8;
        int size() { return end8 - begin4; }
        bool AcceptsNode(void* item);
    };
}

// FUNCTION: 0x00470920
bool Renderer::SubmissionStage::AcceptsNode(void* item)
{
    if (((RenderItem*)item)->vf18()) {
        AffinityDirective** b = begin4;
        AffinityDirective** first;
        if (b == 0 || (unsigned)size() <= 0) {
            first = 0;
        } else {
            if (!(b <= end8))
                _invalid_parameter_noinfo();
            if (!(b < end8))
                _invalid_parameter_noinfo();
            first = b;
        }
        unsigned count = (begin4 == 0) ? 0 : (unsigned)size();
        for (unsigned i = 0; i < count; ++i) {
            if (first[i]->vf04(item))
                return true;
        }
    }
    return false;
}


