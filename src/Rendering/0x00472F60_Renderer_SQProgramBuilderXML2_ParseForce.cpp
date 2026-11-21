#include <wchar.h>
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)

namespace std {
class wstring {
public:
    wstring(const char* s);
    ~wstring();
    wstring& operator=(const wstring& o);
private:
    int pad[7];
};

template<class T> class list {
public:
    void push_back(const T& value);
private:
    int pad[4];
};
}

namespace Renderer {

class ISubmissionOperation {
public:
    static ISubmissionOperation* __cdecl Create(int kind, unsigned short* text);
    static ISubmissionOperation* __cdecl Create(int kind, unsigned short* a, unsigned short* b, void* c);
};

class SubmissionStage {
public:
    void AddOperation(ISubmissionOperation* op);
};

class SQProgramBuilderXML2 {
public:
    void ParseForce(unsigned short* text);
    void SelectStage(unsigned short* name);
private:
    char pad0[0x10];
    SubmissionStage* stage;    // +0x10
    std::list<int> items;      // +0x14
    std::wstring text;         // +0x24
    int field40;               // +0x40
};

}

// FUNCTION: 0x00472F60
void Renderer::SQProgramBuilderXML2::ParseForce(unsigned short* text)
{
    volatile int mode = 0xd;
    unsigned short* string1 = text;
    int state = 0;
    ISubmissionOperation* op = 0;
    if (text == 0) {
        _ReadWriteBarrier();
        string1 = (unsigned short*)wcstok((wchar_t*)string1, L" \t");
    }
    {
        std::wstring s("force");
        this->text = s;
    }
    if (string1 != 0) {
        do {
            if (state == 2) break;
            switch (state) {
            case 0:
                if (_wcsicmp((const wchar_t*)string1, L"semantic") == 0) {
                    mode = 3;
                } else if (_wcsicmp((const wchar_t*)string1, L"material") == 0) {
                    mode = 4;
                }
                state = 1;
                break;
            case 1:
                switch (mode) {
                case 3:
                    op = ISubmissionOperation::Create(3, string1);
                    break;
                case 4: {
                    wchar_t* dot = wcschr((wchar_t*)string1, L'.');
                    if (dot != 0) {
                        int n = ((int)dot - (int)string1) >> 1;
                        string1[n] = 0;
                        op = ISubmissionOperation::Create(4, string1, string1 + n + 1, 0);
                    }
                    break;
                }
                }
                state = 2;
                break;
            }
            string1 = (unsigned short*)wcstok(0, L" \t");
        } while (string1 != 0);
    }
        if (op == 0) {
            _ReadWriteBarrier();
            text = (unsigned short*)3;
            items.push_back((const int&)text);
            field40 = 4;
            return;
        }
        if (state == 2) {
            SelectStage(0);
            stage->AddOperation(op);
            return;
        }
    text = (unsigned short*)3;
    items.push_back((const int&)text);
    field40 = 4;
}
