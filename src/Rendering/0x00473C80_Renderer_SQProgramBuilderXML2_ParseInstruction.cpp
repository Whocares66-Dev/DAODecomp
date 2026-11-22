// best attempt, score 334 (0 = match), Claude Haiku (subscription): Score 334 (330 of 734 bytes differ; first at +0x4). Structure is right: every _wcsicmp chain, the call targets and push forms (push eax for ParseInclude(0), push 0 for ParseExclude(0)), the separate exclude/except ifs (they share one tail-merged body), the depth early exit, and the textSize==0 push_back path all line up. Remaining gap is register allocation: the original keeps this in esi, the wcstok result (string1) in edi, and the SSO constant 8 in ebx (cmp dword [esi+0x3c], ebx; jb), with ebx saved late (push ebx at +0x1e0, not in the prologue). Mine keeps string1 in ebx, so push ebx sits in the prologue (+0x4), and the constant 8 goes to ebp. Tried, none moved it off ebx for string1: declaration order (string1 first, iVar1 first, a lim=8 local declared first); removing the iVar1 local; a TextStorage* pwVar2 local vs inline ternary; unsigned vs int capacity; unsigned short* vs wchar_t* parameter. Diagnostic: dropping the items.push_back line (not a real candidate) did not change the choice either (311, not kept). Untried: a 'this' copy local (Renderer::SQProgramBuilderXML2* self = this) to change allocation order; a helper for the SSO name pointer. Suspicion: the original's allocation order differs from what VC8 gives this shape, or the SSO name read is structured differently (e.g. through a helper or a volatile). The packet's stand-in: std::list<int> items at +0x14, storage union at +0x28, textSize +0x38, unsigned textCapacity +0x3C, unk40 +0x40.
// Candidate for 0x00473C80 Renderer::SQProgramBuilderXML2::ParseInstruction.
#include <list>
#include <string>
#include <wchar.h>

wchar_t* __cdecl wcstok(wchar_t* string, const wchar_t* delimiters);

namespace Renderer {

class SQProgramBuilderXML2 {
public:
    void ParseInstruction(unsigned short* text);
    void ParseInclude(int arg);
    void ParseExclude(int arg);
    void ParseForce(unsigned short* text);
    void ParseForceDraw();
    void ParseSelect();
    void ParseTrigger(unsigned short* text);
    void ParseSort(unsigned short* text);
    void ParseKeepDepth();
    void ParseRender();
    void ParseEffect(unsigned short* text);
    void ParseRequires(unsigned short* text);
    void ParseShadows();
    void ParseSpeedTree();
private:
    char pad0[0x14];
    std::list<int> items;                       // +0x14
    char pad1[0x24 - 0x14 - sizeof(std::list<int>)];
    std::wstring name;
    int unk40;                                  // +0x40
};

}

// FUNCTION: 0x00473C80
void Renderer::SQProgramBuilderXML2::ParseInstruction(unsigned short* text)
{
    wchar_t* string1 = wcstok((wchar_t*)text, L" \t");
    if (string1 != 0) {
        if (_wcsicmp(string1, L"include") == 0) {
            ParseInclude(0);
            return;
        }
        if (_wcsicmp(string1, L"exclude") == 0) {
            ParseExclude(0);
            return;
        }
        if (_wcsicmp(string1, L"except") == 0) {
            ParseExclude(0);
            return;
        }
        if (_wcsicmp(string1, L"force") == 0) {
            ParseForce(0);
            return;
        }
        if (_wcsicmp(string1, L"forcedraw") == 0) {
            ParseForceDraw();
            return;
        }
        if (_wcsicmp(string1, L"select") == 0) {
            ParseSelect();
            return;
        }
        if (_wcsicmp(string1, L"trigger") == 0) {
            ParseTrigger(0);
            return;
        }
        if (_wcsicmp(string1, L"sort") == 0) {
            ParseSort(0);
            return;
        }
        if (_wcsicmp(string1, L"depth") != 0) {
            if (_wcsicmp(string1, L"keep") == 0) {
                ParseKeepDepth();
                return;
            }
            if (_wcsicmp(string1, L"render") == 0) {
                ParseRender();
                return;
            }
            if (_wcsicmp(string1, L"effect") == 0) {
                ParseEffect(0);
                return;
            }
            if (_wcsicmp(string1, L"requires") == 0) {
                ParseRequires(0);
                return;
            }
            if (_wcsicmp(string1, L"shadows") == 0) {
                ParseShadows();
                return;
            }
            if (_wcsicmp(string1, L"speedtree") == 0) {
                ParseSpeedTree();
                return;
            }
            if (!name.empty()) {
            if (_wcsicmp(name.c_str(), L"include") == 0) {
                ParseInclude((int)string1);
                return;
            }
            if (_wcsicmp(name.c_str(), L"exclude") == 0) {
                ParseExclude((int)string1);
                return;
            }
            if (_wcsicmp(name.c_str(), L"except") == 0) {
                ParseExclude((int)string1);
                return;
            }
            if (_wcsicmp(name.c_str(), L"effect") == 0) {
                ParseEffect((unsigned short*)string1);
                return;
            }
            if (_wcsicmp(name.c_str(), L"requires") == 0) {
                ParseRequires((unsigned short*)string1);
                return;
            }
            } else {
                text = (unsigned short*)3;
                items.push_back(*(int*)&text);
                unk40 = 4;
                return;
            }
        }
    }
}
