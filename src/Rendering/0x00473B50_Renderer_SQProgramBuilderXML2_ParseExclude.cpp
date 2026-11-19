#include <wchar.h>

namespace std {
template<class T> class list {
public:
    int pad[4];
    void push_back(const T& v);
};
}

namespace ECBase {
class ECString {
public:
    int pad[7];
    void Assign(unsigned short* s);
};
}

namespace Renderer {

class SubmissionGroup {
public:
    void AddExclusion(void* directive);
};

void* CreateAffinityDirective(int a, void* b);

class SQProgramBuilderXML2 {
public:
    void ParseExclude(int arg);
    void* MakeAffinityDirective(int kind, unsigned short* text);
    void ParseAffinityKind(wchar_t* token, int* out);
private:
    char pad0[0xc];
    SubmissionGroup* group;            // +0x0c
    void* stage;                       // +0x10
    std::list<int> items;              // +0x14
    ECBase::ECString name;             // +0x24
    int field40;                       // +0x40
};

}

// FUNCTION: 0x00473B50
void Renderer::SQProgramBuilderXML2::ParseExclude(int arg)
{
    int state = 0;
    void* directive = 0;
    int kind = 10;
    wchar_t* s = (wchar_t*)arg;
    if (arg == 0) {
        s = wcstok(0, L" \t");
    }
    name.Assign((unsigned short*)L"exclude");
    if (s != 0) {
        do {
            if (state == 2) goto LAB_end;
            switch (state) {
            case 0:
                if (_wcsicmp(s, L"all") == 0) {
                    directive = CreateAffinityDirective(0, 0);
                    state = 2;
                } else {
                    ParseAffinityKind(s, &kind);
                    if (kind == 10) return;
                    state = 1;
                }
                break;
            case 1:
                directive = MakeAffinityDirective(kind, (unsigned short*)s);
                if (directive == 0) return;
                state = 2;
                break;
            }
            s = wcstok(0, L" \t");
        } while (s != 0);
        if (state == 2) {
LAB_end:
            if (directive == 0) {
                arg = 3;
                items.push_back(arg);
                field40 = 4;
            }
            group->AddExclusion(directive);
            return;
        }
    }
    arg = 3;
    items.push_back(arg);
    field40 = 4;
}
