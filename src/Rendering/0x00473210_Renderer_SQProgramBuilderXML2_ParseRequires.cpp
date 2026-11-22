#include <wchar.h>
#include "Renderer/SubmissionClass.h"  // verified class header (tools/adopt.py)
#include "Renderer/ISubmissionSwitch.h"  // verified class header (tools/adopt.py)

namespace std {
template<class T> class list {
public:
    void push_back(const T& v);
private:
    int pad[2];
};
class wstring {
public:
    wstring(const char* s);
    ~wstring();
    void operator=(const wstring& o);
private:
    int pad[7];
};
}

namespace Renderer {

class SubmissionCondition;


class SubmissionStage : public SubmissionClass {};



class SQProgramBuilderXML2 {
public:
    void ParseRequires(unsigned short* text);
    void SelectStage(unsigned short* name);
private:
    char pad0[0x10];
    SubmissionStage* stage;      // +0x10
    std::list<int> items;        // +0x14
    char pad1[0x24 - 0x14 - 8];
    std::wstring name;           // +0x24
    int field40;                 // +0x40
};

}

// FUNCTION: 0x00473210
void Renderer::SQProgramBuilderXML2::ParseRequires(unsigned short* text)
{
    wchar_t* tok = (wchar_t*)text;
    if (text == 0)
        tok = wcstok(0, L" \t");
    {
        std::wstring s("requires");
        name = s;
    }
    SubmissionCondition* cond = 0;
    if (tok != 0) {
        if (_wcsicmp(tok, L"shadows") == 0) {
            tok = wcstok(0, L" \t");
            if (!tok || _wcsicmp(tok, L"enabled") != 0)
                goto fallback;
            cond = (SubmissionCondition*)ISubmissionSwitch::Create(0);
        } else if (_wcsicmp(tok, L"fbeffects") == 0) {
            cond = (SubmissionCondition*)ISubmissionSwitch::Create(1);
        } else {
            text = (unsigned short*)3;
            items.push_back((const int&)text);
            field40 = 4;
            goto fallback;
        }
    }
    if (cond) {
        SelectStage(0);
        stage->SetCondition(cond);
        return;
    }
fallback:
    text = (unsigned short*)3;
    items.push_back((const int&)text);
    field40 = 4;
}
