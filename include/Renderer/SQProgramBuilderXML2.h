#pragma once
#include <wchar.h>
#include <string.h>
#include <stdlib.h>
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
#define _interlockedbittestandset sdk_bittestandset
#define _interlockedbittestandreset sdk_bittestandreset
#define DAO_WSTRING_CONCAT_OPERATIONS
// The matched callers use the external wide-string constructor and pointer assignment.
#define __forceinline __declspec(noinline)
#define storagePadding storagePadding; basic_string& operator=(const wchar_t*)
#define protected public
#include "ECBase/ECString.h"
#undef protected
#undef storagePadding
#undef __forceinline
#undef DAO_WSTRING_CONCAT_OPERATIONS
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include "XMLParser2/IBuilder.h"
#include "Renderer/ISubmissionOperation.h"
#include "Renderer/ISubmissionSwitch.h"
// Isolate partial companion declarations in the verified dependency headers.
namespace std { template<class T> class SubmissionStringDeclarations { public: SubmissionStringDeclarations(); ~SubmissionStringDeclarations(); }; }
#define basic_string SubmissionStringDeclarations
#define SubmissionStage GroupSubmissionStage
#define SubmissionClass GroupSubmissionClass
#include "Renderer/SubmissionGroup.h"
#undef SubmissionClass
#undef SubmissionStage
#undef basic_string
#define vector SubmissionClassVector
#include "Renderer/SubmissionClass.h"
#undef vector
namespace std { template<class T, class Traits, class Alloc> class QueueProgramString; }
#define basic_string QueueProgramString
#define ECDynArray QueueProgramDynArray
#define SubmissionStage QueueProgramStage
#define SubmissionGroup QueueProgramGroup
#define SQProgramBuilderXML2 QueueProgramBuilderLayout
#define CreateAffinityDirective QueueProgramCreateAffinityDirective
#include "Renderer/SubmissionQueueProgram.h"
#undef CreateAffinityDirective
#undef SQProgramBuilderXML2
#undef SubmissionGroup
#undef SubmissionStage
#undef ECDynArray
#undef basic_string
#include <list>
namespace std {
template<> void list<int>::push_back(const int&);
template<> list<int>::~list() throw();
}
namespace Core {
template<class T> struct ListQueue : std::list<T> { ListQueue(int n); };
}
namespace Renderer {
class AffinityDirective;
class SubmissionStage : public SubmissionClass {
public:
    void AddOperation(ISubmissionOperation*);
    void AddAffinityDirective(AffinityDirective*);
    void SetDword_0x70(int);
    int field78;
};
class SQProgramBuilderXML2 : public XMLParser2::IBuilder {
public:
    SQProgramBuilderXML2(void* parser, void* program);
    virtual ~SQProgramBuilderXML2();
    virtual void StartElement(unsigned short* name, unsigned short** attrs);
    virtual void EndElement(unsigned short* name);
    virtual void CharacterData(const wchar_t* text, int count);
    static int __stdcall SplitInstructions(wchar_t* text);
    static int s_instructionLines[0x1000];
    static int __stdcall ParseRenderMode(unsigned short* text);
    static unsigned int __stdcall ParseNodeFlagName(unsigned short* text);
    void SelectStage(unsigned short* name);
    void ParseForceDraw();
    void ParseKeepDepth();
    int GetCurrentState();
    void ReadProgramId(wchar_t** attrs);
    int PopState();
    void* MakeAffinityDirective(int kind, unsigned short* text);
    void ParseForce(unsigned short* text);
    void ParseEffect(unsigned short* text);
    void ParseRequires(unsigned short* text);
    void ParseTrigger(unsigned short* text);
    void ParseSort(unsigned short* text);
    void ParseSelect();
    void ParseRender();
    void ParseSpeedTree();
    void ParseShadows();
    void ParseAffinityKind(wchar_t* token, int* out);
    void ParseInclude(int arg);
    void ParseExclude(int arg);
    void ParseInstruction(unsigned short* text);
    void* xmlParser; // +0x04
    SubmissionQueueProgram* program; // +0x08
    SubmissionGroup* group; // +0x0C
    SubmissionStage* stage; // +0x10
    Core::ListQueue<int> items; // +0x14
    unsigned unk20; // reserved list state at +0x20
    std::wstring text; // +0x24; ECString operations use this same string storage
    int field40; // +0x40
};
}
