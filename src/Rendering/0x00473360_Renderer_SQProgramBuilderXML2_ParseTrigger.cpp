#include <wchar.h>

namespace std {
template<class T> class list {
public:
    void push_back(const T& value);
};
}

namespace ECBase {
class ECString {
public:
    void Assign(unsigned short* s);
    char pad0[0x1c];
};
}

namespace Renderer {

int __cdecl ParseFBEffectEvent(void* eventName);

class ISubmissionOperation {
public:
    static void* __cdecl Create(int a, int b, int c);
};

class SubmissionStage {
public:
    void AddOperation(void* op);
};

class SQProgramBuilderXML2 {
public:
    void ParseTrigger(unsigned short* text);
    void SelectStage(unsigned short* name);
private:
    char pad0[0x10];
    SubmissionStage* stage;                 // +0x10
    std::list<int> items;                   // +0x14
    char pad1[0x24 - 0x14 - sizeof(std::list<int>)];
    ECBase::ECString name;                  // +0x24
    int state40;                            // +0x40
};

}

// FUNCTION: 0x00473360
void Renderer::SQProgramBuilderXML2::ParseTrigger(unsigned short* text)
{
    int pv = 0;
    unsigned short* eventName = text;
    if (text == 0)
        eventName = (unsigned short*)wcstok(0, L" \t");
    name.Assign((unsigned short*)L"trigger");
    int b = ParseFBEffectEvent(eventName);
    switch (b) {
    case 2:
    case 5:
    case 7:
    case 9:
        pv = 0;
        break;
    case 3:
    case 6:
    case 8:
        pv = 2;
        break;
    }
    if (b == 0xb) {
        int v = 3;
        items.push_back(v);
        state40 = 4;
        return;
    }
    void* op = ISubmissionOperation::Create(5, pv, b);
    SelectStage(0);
    stage->AddOperation(op);
}
