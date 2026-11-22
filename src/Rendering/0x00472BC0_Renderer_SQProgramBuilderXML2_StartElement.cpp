extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#include "XMLParser2/IBuilder.h"
namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t*);
    ~wstring();
    wstring& operator=(const wstring&);
};
template<class T> class list {
public:
    int pad[4];
    void push_back(const T&);
};
}
int __cdecl _wcsicmp(const wchar_t*, const wchar_t*);
namespace Renderer {
class SubmissionGroup {
public:
    int pad[8];
    std::wstring name;
    __forceinline void SetName(const std::wstring& value) { name = value; }
};
class SubmissionStage;
// The verified program header also defines an incomplete builder, preventing its inclusion here.
class SubmissionQueueProgram { public: SubmissionGroup* AddGroup(); };
class SQProgramBuilderXML2 : public XMLParser2::IBuilder {
public:
    virtual ~SQProgramBuilderXML2();
    virtual void StartElement(unsigned short* name, unsigned short** attrs);
    virtual void EndElement(unsigned short*);
    virtual void CharacterData(const wchar_t*, int);
    int GetCurrentState();
    void ReadProgramId(wchar_t**);
    void* xmlParser;
    SubmissionQueueProgram* program;
    SubmissionGroup* group;
    SubmissionStage* stage;
    std::list<int> items;
    std::wstring text;
    int field40;
};
}
// FUNCTION: 0x00472BC0
void Renderer::SQProgramBuilderXML2::StartElement(unsigned short* name, unsigned short** attrs)
{
    if (GetCurrentState() == 3)
        return;

    unsigned short* elementName = name;
    _ReadWriteBarrier();
    if (_wcsicmp((const wchar_t*)elementName, L"SubmissionInstruction") == 0) {
        if (GetCurrentState() != 0) {
            attrs = (unsigned short**)3;
            items.push_back((const int&)attrs);
            field40 = 2;
            return;
        }
        name = (unsigned short*)1;
        items.push_back((const int&)name);
        ReadProgramId((wchar_t**)attrs);
        return;
    } else if (_wcsicmp((const wchar_t*)elementName, L"SubmissionGroup") == 0) {
        if (GetCurrentState() != 1 || group) {
            attrs = (unsigned short**)3;
            items.push_back((const int&)attrs);
            field40 = 2;
            return;
        }
        name = (unsigned short*)2;
        items.push_back((const int&)name);
        group = program->AddGroup();
        unsigned short** attributes = attrs;
        _ReadWriteBarrier();
        if (attributes[0] && _wcsicmp((const wchar_t*)attributes[0], L"id") == 0) {
            std::wstring value((const wchar_t*)attributes[1]);
            group->SetName(value);
        }
    } else if (_wcsicmp((const wchar_t*)elementName, L"SubmissionClass") == 0) {
        if (GetCurrentState() != 1 || group) {
            attrs = (unsigned short**)3;
            items.push_back((const int&)attrs);
            field40 = 2;
            return;
        }
        name = (unsigned short*)2;
        items.push_back((const int&)name);
        group = program->AddGroup();
        unsigned short** attributes = attrs;
        _ReadWriteBarrier();
        if (attributes[0] && _wcsicmp((const wchar_t*)attributes[0], L"id") == 0) {
            std::wstring value((const wchar_t*)attributes[1]);
            group->SetName(value);
        }
    }
}
