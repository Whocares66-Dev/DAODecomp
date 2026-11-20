namespace std {
    template<class T> struct vector {
        int pad[4];
        void push_back(const T& v);
    };
}

struct Operation {
    int pad0;
    void* owner;
    int kind;
};

namespace Renderer {
    class SubmissionStage {
    public:
        char pad0[0x20];
        std::vector<unsigned int> items20;
        std::vector<unsigned int> items30;
        std::vector<unsigned int> items40;
        void AddOperation(unsigned int op);
    };
}

// FUNCTION: 0x00472370
void Renderer::SubmissionStage::AddOperation(unsigned int op)
{
    Operation* p = (Operation*)*(volatile unsigned int*)&op;
    switch (p->kind) {
    case 0:
        items20.push_back(op);
        p->owner = this;
        return;
    case 1:
        items40.push_back(op);
        p->owner = this;
        return;
    case 2:
        items30.push_back(op);
        p->owner = this;
        return;
    }
}
