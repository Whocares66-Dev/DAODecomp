namespace std {
template<class T> struct vector {
    int pad[4];
    void push_back(const T& v);
};
}

namespace Renderer {
class SubmissionGroup {
public:
    int pad[16];
    SubmissionGroup();
};

class SubmissionQueueProgram {
public:
    int pad0[2];
    std::vector<unsigned int> groupsA;
    int pad1[8];
    unsigned flags38;
    void SetActiveList(unsigned which);
    void* AddGroup();
};
}

// FUNCTION: 0x0046CC80
void* Renderer::SubmissionQueueProgram::AddGroup()
{
    SubmissionGroup* g = new SubmissionGroup();
    groupsA.push_back((unsigned)g);
    SetActiveList(0);
    flags38 |= 1;
    return g;
}
