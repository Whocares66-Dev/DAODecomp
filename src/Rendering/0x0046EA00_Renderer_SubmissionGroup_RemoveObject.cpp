namespace Core {
    class VectorBase {
    public:
        void GetVectorRange(void*** outBegin, void*** outEnd);
    };
}

namespace Renderer {
    class SubmissionStage {
    public:
        bool RemoveNode(void* item);
    };

    class SubmissionGroup : public Core::VectorBase {
    public:
        bool RemoveObject(void* obj);
    };
}

// FUNCTION: 0x0046EA00
bool Renderer::SubmissionGroup::RemoveObject(void* obj)
{
    void** begin;
    void** end;
    GetVectorRange(&begin, &end);
    void** it = begin;
    void** last = end;
    while (it != last) {
        SubmissionStage* s = reinterpret_cast<SubmissionStage*>(*it);
        s->RemoveNode(obj);
        ++it;
    }
    return false;
}
