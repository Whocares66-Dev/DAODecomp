#include <vector>

namespace Renderer {
    class ExclusionDirective {
    public:
        virtual void f00(int del);
        virtual void f04();
        virtual void f08();
        virtual void f0C(ExclusionDirective* d);
        virtual int GetId();
    };

    class ExclusionEntry {
    public:
        virtual void f00();
        virtual void f04();
        virtual void f08();
        virtual void Merge(ExclusionDirective* d);
        virtual int GetId();
    };

    class SubmissionGroup {
    public:
        std::vector<ExclusionEntry*> unk0;
        std::vector<ExclusionDirective*> unk10;
        void MergeExclusion(ExclusionDirective* directive);
    };
}

static __forceinline Renderer::ExclusionDirective** Data(std::vector<Renderer::ExclusionDirective*>& v)
{
    if (v.size() != 0)
        return &*v.begin();
    return 0;
}

// FUNCTION: 0x0046ED50
void Renderer::SubmissionGroup::MergeExclusion(ExclusionDirective* directive)
{
    int key = directive->GetId();
    size_t n = unk10.size();
    ExclusionDirective** p = Data(unk10);
    for (size_t i = 0; i < n; ++i) {
        if (p[i]->GetId() == key) {
            p[i]->f0C(directive);
            directive->f00(1);
            return;
        }
    }
    unk10.push_back(directive);
}
