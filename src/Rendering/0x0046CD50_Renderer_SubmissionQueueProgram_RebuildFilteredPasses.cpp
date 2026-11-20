#include <vector>
class Core {
public:
    template<class T> void VectorClear(bool release);
};
template<class T> __forceinline T* VectorData(std::vector<T>& v) {
    if (!v.empty()) return &v.front();
    return 0;
}
namespace Renderer {
class SubmissionGroup {
public:
    bool HasIncludes();
};
class SubmissionQueueProgram {
public:
    int pad0[2];
    std::vector<unsigned> groupsA;
    int pad1[(0x44 - 0x18) / 4];
    std::vector<unsigned> groupsB;
    void RebuildFilteredPasses();
};
}
// FUNCTION: 0x0046CD50
void Renderer::SubmissionQueueProgram::RebuildFilteredPasses()
{
    ((Core*)&groupsB)->VectorClear<unsigned>(false);
    unsigned count = groupsA.size();
    unsigned* p = VectorData(groupsA);
    for (unsigned i = 0; i < count; ++i) {
        if (((SubmissionGroup*)p[i])->HasIncludes())
            groupsB.push_back(p[i]);
    }
}

