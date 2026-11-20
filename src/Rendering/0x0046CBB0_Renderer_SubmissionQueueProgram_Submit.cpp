#include <vector>

namespace Renderer {
class SQObject {
public:
    int pad0[3];
    unsigned version;
    std::vector<void*> classes;
    void GetClasses(unsigned int* count, void*** data);
};

class SubmissionQueueGroup {
public:
    int pad0[4];
    std::vector<unsigned int> items;
};

class SubmissionQueueProgram {
public:
    int pad0[0xd];
    unsigned unk34;
    int pad1[1];
    int unk3C;
    unsigned version;
    void Classify(void* obj);
    void Submit(void* obj);
};
}

// FUNCTION: 0x0046CBB0
void Renderer::SubmissionQueueProgram::Submit(void* obj)
{
    SQObject* o = (SQObject*)obj;
    if (o->version != version)
        Classify(obj);
    unsigned int n = (unsigned int)o->classes.size();
    unsigned int count = n;
    void** data;
    o->GetClasses(&count, &data);
    for (unsigned int i = 0; i < count; ++i) {
        SubmissionQueueGroup* g = (SubmissionQueueGroup*)data[i];
        g->items.push_back((unsigned int)obj);
    }
    unk34++;
}
