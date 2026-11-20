#include <vector>

namespace Renderer {
class SubmissionStage {
public:
    ~SubmissionStage();
};

class SubmissionGroup {
public:
    std::vector<void*> unk0;
    void DeleteClasses(bool freeStorage);
};
}

// FUNCTION: 0x0046EC10
void Renderer::SubmissionGroup::DeleteClasses(bool freeStorage)
{
    unsigned int count = (unsigned int)unk0.size();
    for (unsigned int i = 0; i < count; ++i) {
        Renderer::SubmissionStage* s = (Renderer::SubmissionStage*)unk0[i];
        if (s != 0) {
            s->~SubmissionStage();
            operator delete(s);
        }
    }
    if (freeStorage) {
        unk0.clear();
        std::vector<void*>().swap(unk0);
    } else {
        unk0.resize(0, 0);
    }
}
