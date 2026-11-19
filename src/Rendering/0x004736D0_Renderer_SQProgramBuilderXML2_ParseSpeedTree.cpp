#include <wchar.h>

namespace std {
template<class T> struct list {
    int words[4];
    void push_back(const void* value);
};
}

namespace Renderer {

class ISubmissionOperation {
public:
    static void* Create(int kind);
};

class SubmissionStage {
public:
    void AddOperation(void* op);
};

class SQProgramBuilderXML2 {
public:
    void ParseSpeedTree();
private:
    char pad0[0x10];
    SubmissionStage* stage;             // +0x10
    std::list<int> items;               // +0x14
    char pad1[0x40 - 0x14 - sizeof(std::list<int>)];
    int state;                          // +0x40
};

}

// FUNCTION: 0x004736D0
void Renderer::SQProgramBuilderXML2::ParseSpeedTree()
{
    wchar_t* token = wcstok(0, L" \t");
    if (token != 0) {
        if (_wcsicmp(token, L"renderAllFadedTrees") == 0) {
            void* op = ISubmissionOperation::Create(0xc);
            stage->AddOperation(op);
        }
    } else {
        int s = 3;
        items.push_back(&s);
        state = 4;
    }
}
