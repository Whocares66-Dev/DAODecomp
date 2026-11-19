// Candidate for 0x00469850 Renderer::SubmissionQueueNULL::Submit. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
template<class T>
struct vector {
    void push_back(const T& v);
};
}

namespace Renderer {
class SubmissionQueueNULL {
public:
    int pad0[8];                          // +0x00 .. +0x1F
    std::vector<unsigned int> pending;    // +0x20
    void Submit(unsigned int obj);
};
}

// FUNCTION: 0x00469850
void Renderer::SubmissionQueueNULL::Submit(unsigned int obj)
{
    pending.push_back(obj);
}
