#include <windows.h>
#include <wchar.h>

namespace std {
class wstring {
public:
    wstring(const char* s);
    wstring& operator=(const wstring& other);
    ~wstring();
private:
    int pad[7];
};

class list {
public:
    void push_back(const void* value);
private:
    int pad[4];
};
}

namespace Renderer {

class ISubmissionOperation {
public:
    static void* Create(int kind, wchar_t* a, wchar_t* b);
};

class SubmissionStage {
public:
    void AddOperation(void* op);
};

class SQProgramBuilderXML2 {
public:
    void ParseEffect(unsigned short* text);
    void SelectStage(unsigned short* name);
private:
    int pad0[4];                          // +0x00
    SubmissionStage* stage;               // +0x10
    std::list items;                      // +0x14
    std::wstring name;                    // +0x24
    int unk40;                            // +0x40
};

}

// FUNCTION: 0x00473110
void Renderer::SQProgramBuilderXML2::ParseEffect(unsigned short* text)
{
    wchar_t* string = (wchar_t*)text;
    if (text == 0) {
        string = wcstok((wchar_t*)text, L" \t");
    }
    {
        std::wstring tmp("effect");
        name = tmp;
    }
    if (string != 0) {
        wchar_t* dot = wcschr(string, L'.');
        if (dot != 0) {
            int idx = (int)(dot - string);
            string[idx] = L'\0';
            void* op = ISubmissionOperation::Create(6, string, string + idx + 1);
            if (op != 0) {
                SelectStage(0);
                stage->AddOperation(op);
                return;
            }
        }
    }
    text = (unsigned short*)3;
    items.push_back(&text);
    unk40 = 4;
}
