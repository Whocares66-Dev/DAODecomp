namespace std {
    template<class T> struct vector {
        __declspec(noinline) void push_back(const T& v) {
            volatile int y = 0;
        }
    };
}

class AffinityDirective {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual bool Test();
};

namespace Renderer {
    class SubmissionStage {
    public:
        std::vector<unsigned int> items0;
        int pad0[0x6c / 4 - 1];
        unsigned int flags6c;
        __declspec(noinline) void MergeAffinityDirective(AffinityDirective *directive) {
            volatile int x = 0;
        }
        void AddAffinityDirective(AffinityDirective *directive);
    };
}

// FUNCTION: 0x004723D0
void Renderer::SubmissionStage::AddAffinityDirective(AffinityDirective *directive)
{
    AffinityDirective *d = directive;
    if (d) {
        flags6c |= 0x10;
        if (d->Test())
            MergeAffinityDirective(d);
        else
            items0.push_back(*(unsigned int*)&directive);
    }
}
