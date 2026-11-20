#include <vector>

class AffinityDirective {
public:
    virtual void vf00(int freeIt);
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual int vf10();
};

class AffinityItem {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C(AffinityDirective* directive);
    virtual int vf10();
};

namespace Renderer {
    class SubmissionStage {
    public:
        std::vector<unsigned int> items0;
        void MergeAffinityDirective(unsigned int directive);
    };
}

// FUNCTION: 0x004720C0
void Renderer::SubmissionStage::MergeAffinityDirective(unsigned int directive)
{
    int key = ((AffinityDirective*)directive)->vf10();
    unsigned n = items0.size();
    unsigned int* b = items0.size() ? &*items0.begin() : 0;
    unsigned i;
    for (i = 0; i < n; ++i) {
        if (((AffinityItem*)b[i])->vf10() == key) {
            ((AffinityItem*)b[i])->vf0C((AffinityDirective*)directive);
            ((AffinityDirective*)directive)->vf00(1);
            return;
        }
    }
    items0.push_back(directive);
}
