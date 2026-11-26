#pragma once
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)
#include "Core/ListQueue.h"
#include "ECBase/ECString.h"
#include "Renderer/ISubmissionOperation.h"
#include "Renderer/ISubmissionSwitch.h"
#include "Renderer/SubmissionGroup.h"
#include "XMLParser2/IBuilder.h"

template<> void std::list<int>::push_back(const int&);
template<> std::list<int>::~list() throw();

namespace Renderer {
class AffinityDirective;
class SubmissionGroup;
class SubmissionQueueProgram;
class SubmissionStage;

class SQProgramBuilderXML2 : public XMLParser2::IBuilder {
public:
    SQProgramBuilderXML2(void* parser, void* program);                       // 0x00472AF0
    virtual ~SQProgramBuilderXML2();                                         // 0x00472A00
    virtual void StartElement(unsigned short* name, unsigned short** attrs); // 0x00472BC0
    virtual void EndElement(unsigned short* name);                           // 0x00472A80
    virtual void CharacterData(const wchar_t* text, int count);              // 0x00473F60
    static int __stdcall SplitInstructions(wchar_t* text);                   // 0x004724B0
    static int s_instructionLines[0x1000];
    static wchar_t s_characterData[0x200];
    static int __stdcall ParseRenderMode(unsigned short* text);              // 0x004725F0
    static unsigned int __stdcall ParseNodeFlagName(unsigned short* text);   // 0x00472670
    void SelectStage(unsigned short* name);                                  // 0x00472800
    void ParseForceDraw();                                                   // 0x00472850
    void ParseKeepDepth();                                                   // 0x00472870
    int GetCurrentState();                                                   // 0x004728D0
    void ReadProgramId(wchar_t** attrs);                                     // 0x00472900
    int PopState();                                                          // 0x00472A60
    void* MakeAffinityDirective(int kind, unsigned short* text);             // 0x00472E00
    void ParseForce(unsigned short* text);                                   // 0x00472F60
    void ParseEffect(unsigned short* text);                                  // 0x00473110
    void ParseRequires(unsigned short* text);                                // 0x00473210
    void ParseTrigger(unsigned short* text);                                 // 0x00473360
    void ParseSort(unsigned short* text);                                    // 0x00473420
    void ParseSelect();                                                      // 0x00473570
    void ParseRender();                                                      // 0x004735C0
    void ParseSpeedTree();                                                   // 0x004736D0
    void ParseShadows();                                                     // 0x00473730
    void ParseAffinityKind(wchar_t* token, int* out);                        // 0x004738D0
    void ParseInclude(int arg);                                              // 0x004739F0
    void ParseExclude(int arg);                                              // 0x00473B50
    void ParseInstruction(unsigned short* text);                             // 0x00473C80

    void* xmlParser;                                                         // +0x04
    SubmissionQueueProgram* program;                                         // +0x08
    SubmissionGroup* group;                                                  // +0x0C
    SubmissionStage* stage;                                                  // +0x10
    Core::ListQueue<int> items;                                              // +0x14
    ECBase::ECString text;                                                   // +0x24
    int field40;                                                             // +0x40
};
}

typedef char SQProgramBuilderXML2_off_xmlParser[offsetof(Renderer::SQProgramBuilderXML2, xmlParser) == 0x04 ? 1 : -1];
typedef char SQProgramBuilderXML2_off_program[offsetof(Renderer::SQProgramBuilderXML2, program) == 0x08 ? 1 : -1];
typedef char SQProgramBuilderXML2_off_group[offsetof(Renderer::SQProgramBuilderXML2, group) == 0x0C ? 1 : -1];
typedef char SQProgramBuilderXML2_off_stage[offsetof(Renderer::SQProgramBuilderXML2, stage) == 0x10 ? 1 : -1];
typedef char SQProgramBuilderXML2_off_items[offsetof(Renderer::SQProgramBuilderXML2, items) == 0x14 ? 1 : -1];
typedef char SQProgramBuilderXML2_off_text[offsetof(Renderer::SQProgramBuilderXML2, text) == 0x24 ? 1 : -1];
typedef char SQProgramBuilderXML2_off_field40[offsetof(Renderer::SQProgramBuilderXML2, field40) == 0x40 ? 1 : -1];
typedef char SQProgramBuilderXML2_size[sizeof(Renderer::SQProgramBuilderXML2) == 0x44 ? 1 : -1];
