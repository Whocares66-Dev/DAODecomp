#define SubmissionGroup SubmissionGroupLayout
#include "Renderer/SubmissionGroup.h"
#undef SubmissionGroup
#include <list>

// Isolate the program header's partial declarations from the complete types above.
namespace std {
template<class T, class Traits, class Alloc> class QueueProgramString;
template<> void list<int>::push_back(const int&);
template<> basic_string<wchar_t>::basic_string(const wchar_t*);
template<> basic_string<wchar_t>& basic_string<wchar_t>::operator=(const basic_string<wchar_t>&);
}
#define basic_string QueueProgramString
#define ECDynArray QueueProgramDynArray
#define SubmissionStage QueueProgramStage

#define SQProgramBuilderXML2 QueueProgramBuilderLayout
#include "Renderer/SubmissionQueueProgram.h"
#undef SQProgramBuilderXML2

#undef SubmissionStage
#undef ECDynArray
#undef basic_string
#include "XMLParser2/IBuilder.h"
#include <list>
int __cdecl _wcsicmp(const wchar_t*, const wchar_t*);
namespace Renderer {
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
    unsigned unk20;
    std::wstring text;
    int field40;
};
}
struct NameStorage { unsigned words[sizeof(std::wstring) / sizeof(unsigned)]; };
__forceinline void* operator new(size_t, NameStorage& storage) { return storage.words; }
namespace {
// Keep the temporary in aligned storage with the original stack layout.
class TemporaryName {
    NameStorage storage;
public:
    __forceinline TemporaryName(unsigned short** attributes) { new (storage) std::wstring((const wchar_t*)attributes[1]); }
    __forceinline ~TemporaryName() { get().~basic_string(); }
    __forceinline std::wstring& get() { return *reinterpret_cast<std::wstring*>(storage.words); }
};
}
__forceinline void SetName(Renderer::SubmissionGroup* group, const std::wstring& name) { reinterpret_cast<Renderer::SubmissionGroupLayout*>(group)->name = name; }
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
            TemporaryName value(attributes);
            SetName(group, value.get());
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
            TemporaryName value(attributes);
            SetName(group, value.get());
        }
    }
}
