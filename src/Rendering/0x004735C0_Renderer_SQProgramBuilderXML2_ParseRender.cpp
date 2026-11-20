#include <wchar.h>
#include <stdlib.h>

namespace std {
template<class T> class list {
public:
    int pad[4];
    void push_back(const T& v);
};
}

namespace Renderer {

class SubmissionStage {
public:
    char pad0[0x78];
    int field78;
    void SetDword_0x70(int v);
};

class SubmissionGroup;

class SQProgramBuilderXML2 {
public:
    void ParseRender();
    void SelectStage(unsigned short* name);
    int ParseRenderMode(unsigned short* text);
private:
    char pad0[0xc];
    SubmissionGroup* group;        // +0x0c
    SubmissionStage* stage;        // +0x10
    std::list<int> items;          // +0x14
    char pad1[0x40 - 0x14 - sizeof(std::list<int>)];
    int field40;                   // +0x40
};

}

// FUNCTION: 0x004735C0
void Renderer::SQProgramBuilderXML2::ParseRender()
{
    int mode = 4;
    wchar_t* tok = wcstok(0, L" \t");
    int state = 0;
    if (tok != 0) {
        do {
            if (state == 4)
                return;
            switch (state) {
            case 0:
                if (_wcsicmp(tok, L"with") == 0)
                    state = 1;
                else
                    state = 2;
                break;
            case 2:
                SelectStage(0);
                mode = ParseRenderMode((unsigned short*)tok);
                stage->SetDword_0x70(mode);
                switch (mode) {
                case 2: state = 3; break;
                default: state = 4; break;
                }
                break;
            case 3:
                switch (mode) {
                case 2: stage->field78 = _wtoi(tok); break;
                }
                state = 4;
                break;
            }
            if (state == 1) {
                tok = wcstok(0, L" \t");
                state = 2;
            } else if (state == 3) {
                tok = wcstok(0, L" \t");
            }
        } while (tok != 0);
        if (state == 4)
            return;
    }
    int local = 3;
    items.push_back(local);
    field40 = 4;
}
