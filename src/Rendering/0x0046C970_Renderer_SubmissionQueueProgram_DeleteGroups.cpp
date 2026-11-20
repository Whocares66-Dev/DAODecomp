#include <vector>

namespace Renderer {
class SubmissionGroup {
public:
    ~SubmissionGroup();
};

class SubmissionQueueProgram : public std::vector<void*> {
public:
    void DeleteGroups(bool freeStorage);
};
}

// FUNCTION: 0x0046C970
void Renderer::SubmissionQueueProgram::DeleteGroups(bool freeStorage)
{
    unsigned int count = (unsigned int)size();
    for (unsigned int i = 0; i < count; ++i) {
        Renderer::SubmissionGroup* g = (Renderer::SubmissionGroup*)(*this)[i];
        if (g != 0) {
            g->~SubmissionGroup();
            operator delete(g);
        }
    }
    if (freeStorage) {
        clear();
        std::vector<void*>().swap(*this);
    } else {
        resize(0, 0);
    }
}
