#include <wchar.h>

namespace ECBase {
class ECString {
public:
    int pad[7];
    ECString* Assign(const wchar_t* s);
};
}

namespace std {
template<class T> class list {
public:
    int pad[4];
    void push_back(const T& v);
};
}

namespace Renderer {

class AffinityDirective;
void* CreateAffinityDirective(int kind, const void* text);

class SubmissionStage {
public:
    void AddAffinityDirective(AffinityDirective* directive);
};

class SQProgramBuilderXML2 {
public:
    void ParseInclude(int arg);
    void SelectStage(unsigned short* name);
    void* MakeAffinityDirective(int kind, unsigned short* text);
    void ParseAffinityKind(wchar_t* token, int* out);
private:
    char pad0[0x10];
    SubmissionStage* stage;       // +0x10
    std::list<int> items;         // +0x14
    ECBase::ECString name;        // +0x24
    int field40;                  // +0x40
};

}

// FUNCTION: 0x004739F0
void Renderer::SQProgramBuilderXML2::ParseInclude(int arg)
{
    wchar_t* token = (wchar_t*)arg;
    if (arg == 0) {
        token = wcstok(0, L" \t");
    }
    int parseState = 0;
    AffinityDirective* directive = 0;
    arg = 10;
    name.Assign(L"include");
    if (token != 0) {
        do {
            if (parseState == 4) break;
            switch (parseState) {
            case 0:
                parseState = _wcsicmp(token, L"all");
                if (parseState == 0) {
                    directive = (AffinityDirective*)CreateAffinityDirective(0, 0);
                    parseState = 2;
                } else {
                    ParseAffinityKind(token, &arg);
                    if (arg == 10) {
                        return;
                    }
                    parseState = 1;
                }
                break;
            case 1:
                directive = (AffinityDirective*)MakeAffinityDirective(arg, (unsigned short*)token);
                if (directive == 0) {
                    return;
                }
                parseState = 2;
                break;
            case 2:
                parseState = _wcsicmp(token, L"in");
                if (parseState != 0) {
                    arg = 3;
                    items.push_back(arg);
                    field40 = 4;
                    return;
                }
                parseState = 3;
                break;
            case 3:
                SelectStage((unsigned short*)token);
                parseState = 4;
                break;
            }
            token = wcstok(0, L" \t");
        } while (token != 0);
    }
    if (directive == 0) {
        arg = 3;
        items.push_back(arg);
        field40 = 4;
        return;
    }
    if (parseState == 2) {
        SelectStage(0);
        stage->AddAffinityDirective(directive);
    } else if (parseState == 4) {
        stage->AddAffinityDirective(directive);
    } else {
        arg = 3;
        items.push_back(arg);
        field40 = 4;
    }
}
