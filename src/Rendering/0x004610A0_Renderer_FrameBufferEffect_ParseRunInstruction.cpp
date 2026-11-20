// Candidate for 0x004610A0 Renderer::FrameBufferEffect::ParseRunInstruction.

extern "C" wchar_t* __cdecl wcstok(wchar_t* string, const wchar_t* delimiters);
extern "C" int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);

extern void* g_pendingFBBind;

namespace Renderer {

class FBIRunSemantic {
public:
    FBIRunSemantic(void* filter, void* semantic, void* target);
    virtual ~FBIRunSemantic();
public:
    unsigned char flag;
    char pad[0x13];
};

class FrameBufferFilter {
public:
    void* FindSemantic(wchar_t* name);
    void AddInstruction(void* instruction);
};

class FrameBufferEffect {
public:
    static bool ParseRunInstruction(FrameBufferFilter* effect, unsigned short* unused) throw();
};

}

// FUNCTION: 0x004610A0
bool Renderer::FrameBufferEffect::ParseRunInstruction(FrameBufferFilter* effect, unsigned short* unused) throw() {
    FBIRunSemantic* instruction;
    wchar_t* token = wcstok(0, L" \t");
    if (token == 0 || _wcsicmp(token, L"preferred") == 0) {
        void* target = effect->FindSemantic(0);
        if (target == 0) {
            return false;
        }
        instruction = new FBIRunSemantic(effect, target, g_pendingFBBind);
    } else {
        if (_wcsicmp(token, L"semantic") != 0) {
            return false;
        }
        wchar_t* name = wcstok(0, L" \t");
        if (name == 0) {
            return false;
        }
        void* target = effect->FindSemantic(name);
        if (target == 0) {
            return false;
        }
        instruction = new FBIRunSemantic(effect, target, g_pendingFBBind);
    }
    g_pendingFBBind = 0;
    if (instruction != 0) {
        if (instruction->flag != 0) {
            effect->AddInstruction(instruction);
            return true;
        }
        delete instruction;
    }
    return false;
}
