#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
namespace std {
    template<class T> class vector {
    public:
        void push_back(const T& v);
    };
}

namespace Renderer {
    class ExclusionDirective {
    public:
        virtual void unk0();
        virtual void unk4();
        virtual bool unk8();
    };

    class SubmissionGroup {
    public:
        int pad0[4];
        std::vector<ExclusionDirective*> unk10;
        void MergeExclusion(ExclusionDirective* directive);
        void AddExclusion(ExclusionDirective* directive);
    };
}

// FUNCTION: 0x0046F040
void Renderer::SubmissionGroup::AddExclusion(ExclusionDirective* directive)
{
    ExclusionDirective* copy = directive;
    if (copy != 0) {
        _ReadWriteBarrier();
        ExclusionDirective* d = copy;
        if (d->unk8()) {
            MergeExclusion(d);
            return;
        }
        unk10.push_back(directive);
    }
}




