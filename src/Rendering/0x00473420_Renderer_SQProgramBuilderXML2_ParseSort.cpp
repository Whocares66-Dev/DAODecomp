#include <wchar.h>
#include "XMLParser2/IBuilder.h"

namespace std {
template<class T> class list {
public:
    void push_back(const T& v);
};
}

namespace Renderer {

class ISubmissionOperation;
class SubmissionStage {
public:
    void AddOperation(ISubmissionOperation* op);
};

class ISubmissionOperation {
public:
    static ISubmissionOperation* Create(int type);
};

class SQProgramBuilderXML2 : public XMLParser2::IBuilder {
public:
    void SelectStage(unsigned short* name);
    void ParseSort(unsigned short* text);
private:
    char pad0[0x0c];
    SubmissionStage* stage;                  // +0x10
    std::list<int> items;        // +0x14
    char pad1[0x40 - 0x14 - sizeof(std::list<int>)];
    int field40;                               // +0x40
};

}

extern "C" wchar_t* __cdecl wcstok(wchar_t* string, const wchar_t* delimiters);

// FUNCTION: 0x00473420
void Renderer::SQProgramBuilderXML2::ParseSort(unsigned short* text)
{
    // Read the incoming token before initializing the parser state.
    wchar_t* tok = (wchar_t*)(unsigned short* volatile&)text;
    int state = 0;
    int material = 0;
    int type = 0;
    if (tok == 0) {
        tok = wcstok(0, L" \t");
    }
    while (tok != 0) {
        if (state == 3) break;
        switch (state) {
        case 0:
            state = 1;
            break;
        case 1:
            if (_wcsicmp(tok, L"distance") == 0) {
                material = 0;
                state = 2;
            } else if (_wcsicmp(tok, L"material") == 0) {
                material = 1;
                state = 3;
            }
            break;
        case 2:
            if (_wcsicmp(tok, L"nearest") == 0) {
                type = 0;
                state = 3;
            } else {
                if (_wcsicmp(tok, L"farthest") == 0) {
                    type = 1;
                }
                state = 3;
            }
            break;
        }
        tok = wcstok(0, L" \t");
    }
    ISubmissionOperation* op = 0;
    switch (material) {
    case 0:
        if (type == 0) op = ISubmissionOperation::Create(type);
        else if (type == 1) op = ISubmissionOperation::Create(type);
        break;
    case 1: op = ISubmissionOperation::Create(2); break;
    }
    if (op == 0) {
        text = (unsigned short*)3;
        items.push_back((const int&)text);
        field40 = 4;
    } else {
        SelectStage(0);
        stage->AddOperation(op);
    }
}
