#include "Renderer/SQProgramBuilderXML2.h"
#include "ECStack.h"
#include "XMLParser2/ExpatApi.h"
#include "XMLParser2/IXMLParser.h"
#include "XMLParser2/XMLBuilderBase.h"
#include "Renderer/SubmissionQueueProgram.h"

extern ECBase::ECString g_emptyString;
template __declspec(noinline) std::pair<std::list<int>::iterator, bool>::pair();
struct NameStorage
{
    unsigned words[sizeof(ECBase::ECString) / sizeof(unsigned)];
};
__forceinline void *operator new(size_t, NameStorage &storage)
{
    return storage.words;
}
namespace
{
class TemporaryName
{
    NameStorage storage;

  public:
    __forceinline TemporaryName(const char *value)
    {
        new (storage) ECBase::ECString(value);
    }
    __forceinline TemporaryName(unsigned short **attributes)
    {
        new (storage) ECBase::ECString((const wchar_t *)attributes[1]);
    }
    __forceinline ~TemporaryName()
    {
        get().~ECString();
    }
    __forceinline ECBase::ECString &get()
    {
        return *reinterpret_cast<ECBase::ECString *>(storage.words);
    }
};
} // namespace
// Companion headers retain std::wstring layouts; these call sites use pool
// strings.
__forceinline void SetName(Renderer::SubmissionGroup *group, const ECBase::ECString &name)
{
    reinterpret_cast<ECBase::ECString &>(group->name) = name;
}
namespace Graphics
{
unsigned __int64 ParseMaterialCategory(const wchar_t *);
}
namespace Renderer
{
int __cdecl ParseFBEffectEvent(const wchar_t *);
}

// From
// src/Rendering/0x004724B0_Renderer_SQProgramBuilderXML2_SplitInstructions.cpp

namespace Renderer
{
bool __stdcall StripHashComment(wchar_t *text);
}

// FUNCTION: 0x004724B0
int __stdcall Renderer::SQProgramBuilderXML2::SplitInstructions(wchar_t *text)
{
    int count = 0;
    wchar_t *tok = wcstok(text, L",");
    if (tok != 0)
    {
        char *dst = (char *)s_instructionLines;
        do
        {
            int skip = 0;
            int len = wcslen(tok);
            do
            {
                if (tok[skip] != L'\t' && tok[skip] != L' ')
                    break;
                skip = skip + 1;
            } while (skip < len);
            len = len - skip;
            if (len != 0 && len * 2 <= 0x200)
            {
                memset(dst, 0, 0x200);
                memcpy(dst, tok + skip, len * 4);
                count = count + 1;
                dst = dst + 0x400;
            }
            if ((int)dst >= (int)(s_instructionLines + 0x1000))
                return count;
            tok = wcstok(0, L",");
        } while (tok != 0);
    }
    return count;
}

// From
// src/Rendering/0x004725F0_Renderer_SQProgramBuilderXML2_ParseRenderMode.cpp
// FUNCTION: 0x004725F0
int __stdcall Renderer::SQProgramBuilderXML2::ParseRenderMode(unsigned short *text)
{
    int mode = 4;
    if (text != 0)
    {
        if (_wcsicmp((const wchar_t *)text, L"multipass") == 0)
        {
            mode = 0;
        }
        else if (_wcsicmp((const wchar_t *)text, L"disabled") == 0)
        {
            mode = 1;
        }
        else if (_wcsicmp((const wchar_t *)text, L"batched") == 0)
        {
            mode = 3;
        }
        else if (_wcsicmp((const wchar_t *)text, L"pass") == 0)
        {
            mode = 2;
        }
    }
    return mode;
}

// From
// src/Rendering/0x00472670_Renderer_SQProgramBuilderXML2_ParseNodeFlagName.cpp
// FUNCTION: 0x00472670
unsigned int __stdcall Renderer::SQProgramBuilderXML2::ParseNodeFlagName(unsigned short *text)
{
    if (_wcsicmp((const wchar_t *)text, L"occluder") == 0)
    {
        return 1;
    }
    if (_wcsicmp((const wchar_t *)text, L"cutout") == 0)
    {
        return 2;
    }
    if (_wcsicmp((const wchar_t *)text, L"toolswireframe") == 0)
    {
        return 4;
    }
    if (_wcsicmp((const wchar_t *)text, L"fadeoutobject") == 0)
    {
        return 0x10;
    }
    if (_wcsicmp((const wchar_t *)text, L"fadeoutpreemitter") == 0)
    {
        return 0x80000;
    }
    if (_wcsicmp((const wchar_t *)text, L"LODFade") == 0)
    {
        return 0x20;
    }
    if (_wcsicmp((const wchar_t *)text, L"transparent") == 0)
    {
        return 0x40;
    }
    if (_wcsicmp((const wchar_t *)text, L"noDepthTest") == 0)
    {
        return 0x80;
    }
    if (_wcsicmp((const wchar_t *)text, L"hidden") == 0)
    {
        return 0x400;
    }
    if (_wcsicmp((const wchar_t *)text, L"sorted_emitter") == 0)
    {
        return 0x8000;
    }
    if (_wcsicmp((const wchar_t *)text, L"invisiblecaster") == 0)
    {
        return 0x10000;
    }
    if (_wcsicmp((const wchar_t *)text, L"unsupportedcaster") == 0)
    {
        return 0x20000;
    }
    return _wcsicmp((const wchar_t *)text, L"ignore_distortion") == 0 ? 0x40000 : 0;
}

// From src/Rendering/0x00472800_Renderer_SQProgramBuilderXML2_SelectStage.cpp
// FUNCTION: 0x00472800
void Renderer::SQProgramBuilderXML2::SelectStage(unsigned short *name)
{
    if (group != 0)
    {
        if (name != 0)
        {
            SubmissionStage *found = reinterpret_cast<SubmissionStage *>(group->FindClass((const wchar_t *)name));
            if (found == 0)
            {
                SubmissionStage *added = group->AddClass();
                stage = added;
                reinterpret_cast<ECBase::ECString *>(&added->name50)->Assign((const wchar_t *)name);
                return;
            }
            stage = found;
        }
        else
        {
            if (stage != 0)
                return;
            stage = group->AddClass();
        }
    }
}

// From
// src/Rendering/0x00472850_Renderer_SQProgramBuilderXML2_ParseForceDraw.cpp
// FUNCTION: 0x00472850
void Renderer::SQProgramBuilderXML2::ParseForceDraw()
{
    reinterpret_cast<SubmissionClass *>(stage)->SetForceDraw(true);
    text = g_emptyString;
}

// From
// src/Rendering/0x00472870_Renderer_SQProgramBuilderXML2_ParseKeepDepth.cpp
// FUNCTION: 0x00472870
void Renderer::SQProgramBuilderXML2::ParseKeepDepth()
{
    wchar_t *token = wcstok(0, L" \t");
    if (token != 0)
    {
        SelectStage(0);
        if (_wcsicmp(token, L"copy") == 0)
        {
            reinterpret_cast<SubmissionClass *>(stage)->SetKeepCopy(true);
            return;
        }
        if (_wcsicmp(token, L"original") == 0)
        {
            reinterpret_cast<SubmissionClass *>(stage)->SetKeepCopy(false);
        }
    }
}

// From
// src/Rendering/0x004728D0_Renderer_SQProgramBuilderXML2_GetCurrentState.cpp
// FUNCTION: 0x004728D0
int Renderer::SQProgramBuilderXML2::GetCurrentState()
{
    ECStack<int>::Cursor key;
    int *p = reinterpret_cast<ECStack<int> *>(&items)->Top(&key);
    return *p;
}

// From src/Rendering/0x00472900_Renderer_SQProgramBuilderXML2_ReadProgramId.cpp
// FUNCTION: 0x00472900
void Renderer::SQProgramBuilderXML2::ReadProgramId(wchar_t **attrs)
{
    int state = GetCurrentState();
    if (state != 3)
    {
        switch (state)
        {
        case 1:
            if (_wcsicmp(attrs[0], L"id") == 0)
            {
                program->name = ECBase::ECString(attrs[1]);
            }
            break;
        }
    }
}

// FUNCTION: 0x004729A0
template <> int Core::ListQueue<int>::PopBack()
{
    if (!this->empty())
    {
        int value = this->back();
        this->pop_back();
        return value;
    }
    return this->defaultValue;
}

// From
// src/Rendering/0x00472A00_Renderer_SQProgramBuilderXML2_SQProgramBuilderXML2.cpp
// FUNCTION: 0x00472A00
Renderer::SQProgramBuilderXML2::~SQProgramBuilderXML2()
{
}

// From src/Rendering/0x00472A60_Renderer_SQProgramBuilderXML2_PopState.cpp
// FUNCTION: 0x00472A60
int Renderer::SQProgramBuilderXML2::PopState()
{
    if (!items.empty())
        return items.PopBack();
    return 3;
}

// From src/Rendering/0x00472A80_Renderer_SQProgramBuilderXML2_EndElement.cpp
// FUNCTION: 0x00472A80
void Renderer::SQProgramBuilderXML2::EndElement(unsigned short *name)
{
    int state = GetCurrentState();
    if (state != 3)
    {
        PopState();
        if (_wcsicmp((wchar_t *)name, L"SubmissionGroup") == 0 || _wcsicmp((wchar_t *)name, L"SubmissionClass") == 0)
        {
            stage = 0;
            group = 0;
        }
    }
}

// From
// src/Rendering/0x00472AF0_Renderer_SQProgramBuilderXML2_SQProgramBuilderXML2.cpp
// FUNCTION: 0x00472AF0
Renderer::SQProgramBuilderXML2::SQProgramBuilderXML2(void *parser, void *program)
    : xmlParser((void *)((XMLParser2::IXMLParser *)parser)->GetExpatParser()),
      program((SubmissionQueueProgram *)program), items(0), text()
{
    XML_ParserReset(xmlParser, 0);
    XML_SetUserData(xmlParser, this);
    XML_SetElementHandler(xmlParser, (void *)XMLParser2::XMLBuilderBase::StartElementCallback,
                          (void *)XMLParser2::XMLBuilderBase::EndElementCallback);
    XML_SetCharacterDataHandler(xmlParser, (void *)XMLParser2::XMLBuilderBase::CharacterDataCallback);
    group = 0;
    stage = 0;
    int zero = 0;
    items.push_back(zero);
    errorCode = 0;
}

// From src/Rendering/0x00472BC0_Renderer_SQProgramBuilderXML2_StartElement.cpp
// FUNCTION: 0x00472BC0
void Renderer::SQProgramBuilderXML2::StartElement(unsigned short *name, unsigned short **attrs)
{
    if (GetCurrentState() == 3)
        return;

    unsigned short *elementName = name;
    _ReadWriteBarrier();
    if (_wcsicmp((const wchar_t *)elementName, L"SubmissionInstruction") == 0)
    {
        if (GetCurrentState() != 0)
        {
            attrs = (unsigned short **)3;
            items.push_back((const int &)attrs);
            errorCode = 2;
            return;
        }
        name = (unsigned short *)1;
        items.push_back((const int &)name);
        ReadProgramId((wchar_t **)attrs);
        return;
    }
    else if (_wcsicmp((const wchar_t *)elementName, L"SubmissionGroup") == 0)
    {
        if (GetCurrentState() != 1 || group)
        {
            attrs = (unsigned short **)3;
            items.push_back((const int &)attrs);
            errorCode = 2;
            return;
        }
        name = (unsigned short *)2;
        items.push_back((const int &)name);
        group = program->AddGroup();
        unsigned short **attributes = attrs;
        _ReadWriteBarrier();
        if (attributes[0] && _wcsicmp((const wchar_t *)attributes[0], L"id") == 0)
        {
            TemporaryName value(attributes);
            SetName(group, value.get());
        }
    }
    else if (_wcsicmp((const wchar_t *)elementName, L"SubmissionClass") == 0)
    {
        if (GetCurrentState() != 1 || group)
        {
            attrs = (unsigned short **)3;
            items.push_back((const int &)attrs);
            errorCode = 2;
            return;
        }
        name = (unsigned short *)2;
        items.push_back((const int &)name);
        group = program->AddGroup();
        unsigned short **attributes = attrs;
        _ReadWriteBarrier();
        if (attributes[0] && _wcsicmp((const wchar_t *)attributes[0], L"id") == 0)
        {
            TemporaryName value(attributes);
            SetName(group, value.get());
        }
    }
}

// From
// src/Rendering/0x00472E00_Renderer_SQProgramBuilderXML2_MakeAffinityDirective.cpp
// FUNCTION: 0x00472E00
void *Renderer::SQProgramBuilderXML2::MakeAffinityDirective(int kind, unsigned short *text)
{
    int type = kind;
    void *result = 0;
    switch (kind)
    {
    case 1: {
        unsigned __int64 cat = Graphics::ParseMaterialCategory(reinterpret_cast<const wchar_t *>(text));
        if (!cat)
        {
            text = (unsigned short *)3;
            items.push_back((const int &)text);
            errorCode = 4;
            return 0;
        }
        else
        {
            result = CreateAffinityDirective(type, &cat);
        }
        break;
    }
    case 3:
    case 4:
        return CreateAffinityDirective(kind, text);
    case 2: {
        int flag = ((int(__thiscall *)(SQProgramBuilderXML2 *, unsigned short *)) & ParseNodeFlagName)(this, text);
        if (!flag)
        {
            text = (unsigned short *)3;
            items.push_back((const int &)text);
            errorCode = 4;
            return 0;
        }
        else
        {
            result = CreateAffinityDirective(type, &flag);
        }
        break;
    }
    case 7:
        text = (unsigned short *)_wtoi((wchar_t *)text);
        return CreateAffinityDirective(type, &text);
    case 8:
        text = (unsigned short *)_wtoi((wchar_t *)text);
        return CreateAffinityDirective(type, &text);
    case 9:
        *(bool *)&text = _wcsicmp((wchar_t *)text, L"true") == 0;
        result = CreateAffinityDirective(type, &text);
    }
    return result;
}

// From src/Rendering/0x00472F60_Renderer_SQProgramBuilderXML2_ParseForce.cpp
// FUNCTION: 0x00472F60
void Renderer::SQProgramBuilderXML2::ParseForce(unsigned short *text)
{
    volatile int mode = 0xd;
    unsigned short *string1 = text;
    int state = 0;
    ISubmissionOperation *op = 0;
    if (text == 0)
    {
        _ReadWriteBarrier();
        string1 = (unsigned short *)wcstok((wchar_t *)string1, L" \t");
    }
    {
        TemporaryName s("force");
        this->text = s.get();
    }
    if (string1 != 0)
    {
        do
        {
            if (state == 2)
                break;
            switch (state)
            {
            case 0:
                if (_wcsicmp((const wchar_t *)string1, L"semantic") == 0)
                {
                    mode = 3;
                }
                else if (_wcsicmp((const wchar_t *)string1, L"material") == 0)
                {
                    mode = 4;
                }
                state = 1;
                break;
            case 1:
                switch (mode)
                {
                case 3:
                    op = ((ISubmissionOperation * (__cdecl *)(int, ...)) & ISubmissionOperation::Create)(3, string1);
                    break;
                case 4: {
                    wchar_t *dot = wcschr((wchar_t *)string1, L'.');
                    if (dot != 0)
                    {
                        int n = ((int)dot - (int)string1) >> 1;
                        string1[n] = 0;
                        op = ((ISubmissionOperation * (__cdecl *)(int, ...)) &
                              ISubmissionOperation::Create)(4, string1, string1 + n + 1, 0);
                    }
                    break;
                }
                }
                state = 2;
                break;
            }
            string1 = (unsigned short *)wcstok(0, L" \t");
        } while (string1 != 0);
    }
    if (op == 0)
    {
        _ReadWriteBarrier();
        text = (unsigned short *)3;
        items.push_back((const int &)text);
        errorCode = 4;
        return;
    }
    if (state == 2)
    {
        SelectStage(0);
        stage->AddOperation((unsigned int)op);
        return;
    }
    text = (unsigned short *)3;
    items.push_back((const int &)text);
    errorCode = 4;
}

// From src/Rendering/0x00473110_Renderer_SQProgramBuilderXML2_ParseEffect.cpp
// FUNCTION: 0x00473110
void Renderer::SQProgramBuilderXML2::ParseEffect(unsigned short *text)
{
    wchar_t *string = (wchar_t *)text;
    if (text == 0)
    {
        string = wcstok((wchar_t *)text, L" \t");
    }
    {
        TemporaryName tmp("effect");
        this->text = tmp.get();
    }
    if (string != 0)
    {
        wchar_t *dot = wcschr(string, L'.');
        if (dot != 0)
        {
            int idx = (int)(dot - string);
            string[idx] = L'\0';
            ISubmissionOperation *op = ((ISubmissionOperation * (__cdecl *)(int, ...)) &
                                        ISubmissionOperation::Create)(6, string, string + idx + 1);
            if (op != 0)
            {
                SelectStage(0);
                stage->AddOperation((unsigned int)op);
                return;
            }
        }
    }
    text = (unsigned short *)3;
    items.push_back((const int &)text);
    errorCode = 4;
}

// From src/Rendering/0x00473210_Renderer_SQProgramBuilderXML2_ParseRequires.cpp
// FUNCTION: 0x00473210
void Renderer::SQProgramBuilderXML2::ParseRequires(unsigned short *text)
{
    wchar_t *tok = (wchar_t *)text;
    if (text == 0)
        tok = wcstok(0, L" \t");
    {
        TemporaryName s("requires");
        this->text = s.get();
    }
    SubmissionCondition *cond = 0;
    if (tok != 0)
    {
        if (_wcsicmp(tok, L"shadows") == 0)
        {
            tok = wcstok(0, L" \t");
            if (!tok || _wcsicmp(tok, L"enabled") != 0)
                goto fallback;
            cond = (SubmissionCondition *)ISubmissionSwitch::Create(0);
        }
        else if (_wcsicmp(tok, L"fbeffects") == 0)
        {
            cond = (SubmissionCondition *)ISubmissionSwitch::Create(1);
        }
        else
        {
            text = (unsigned short *)3;
            items.push_back((const int &)text);
            errorCode = 4;
            goto fallback;
        }
    }
    if (cond)
    {
        SelectStage(0);
        reinterpret_cast<SubmissionClass *>(stage)->SetCondition(cond);
        return;
    }
fallback:
    text = (unsigned short *)3;
    items.push_back((const int &)text);
    errorCode = 4;
}

// From src/Rendering/0x00473360_Renderer_SQProgramBuilderXML2_ParseTrigger.cpp
// FUNCTION: 0x00473360
void Renderer::SQProgramBuilderXML2::ParseTrigger(unsigned short *text)
{
    int pv = 0;
    unsigned short *eventName = text;
    if (text == 0)
        eventName = (unsigned short *)wcstok(0, L" \t");
    this->text.Assign(L"trigger");
    int b = ParseFBEffectEvent(reinterpret_cast<const wchar_t *>(eventName));
    switch (b)
    {
    case 2:
    case 5:
    case 7:
    case 9:
        pv = 0;
        break;
    case 3:
    case 6:
    case 8:
        pv = 2;
        break;
    }
    if (b == 0xb)
    {
        int v = 3;
        items.push_back(v);
        errorCode = 4;
        return;
    }
    ISubmissionOperation *op =
        ((ISubmissionOperation * (__cdecl *)(int, ...)) & ISubmissionOperation::Create)(5, (void *)pv, (void *)b);
    SelectStage(0);
    stage->AddOperation((unsigned int)op);
}

// From src/Rendering/0x00473420_Renderer_SQProgramBuilderXML2_ParseSort.cpp
// FUNCTION: 0x00473420
void Renderer::SQProgramBuilderXML2::ParseSort(unsigned short *text)
{
    // Read the incoming token before initializing the parser state.
    wchar_t *tok = (wchar_t *)(unsigned short *volatile &)text;
    int state = 0;
    int material = 0;
    int type = 0;
    if (tok == 0)
    {
        tok = wcstok(0, L" \t");
    }
    while (tok != 0)
    {
        if (state == 3)
            break;
        switch (state)
        {
        case 0:
            state = 1;
            break;
        case 1:
            if (_wcsicmp(tok, L"distance") == 0)
            {
                material = 0;
                state = 2;
            }
            else if (_wcsicmp(tok, L"material") == 0)
            {
                material = 1;
                state = 3;
            }
            break;
        case 2:
            if (_wcsicmp(tok, L"nearest") == 0)
            {
                type = 0;
                state = 3;
            }
            else
            {
                if (_wcsicmp(tok, L"farthest") == 0)
                {
                    type = 1;
                }
                state = 3;
            }
            break;
        }
        tok = wcstok(0, L" \t");
    }
    ISubmissionOperation *op = 0;
    switch (material)
    {
    case 0:
        if (type == 0)
            op = ((ISubmissionOperation * (__cdecl *)(int, ...)) & ISubmissionOperation::Create)(type);
        else if (type == 1)
            op = ((ISubmissionOperation * (__cdecl *)(int, ...)) & ISubmissionOperation::Create)(type);
        break;
    case 1:
        op = ((ISubmissionOperation * (__cdecl *)(int, ...)) & ISubmissionOperation::Create)(2);
        break;
    }
    if (op == 0)
    {
        text = (unsigned short *)3;
        items.push_back((const int &)text);
        errorCode = 4;
    }
    else
    {
        SelectStage(0);
        stage->AddOperation((unsigned int)op);
    }
}

// From src/Rendering/0x00473570_Renderer_SQProgramBuilderXML2_ParseSelect.cpp
// FUNCTION: 0x00473570
void Renderer::SQProgramBuilderXML2::ParseSelect()
{
    wchar_t *name = wcstok(0, L" \t");
    if (name == 0)
    {
        items.push_back(3);
        errorCode = 1;
    }
    SelectStage((unsigned short *)name);
    text = g_emptyString;
}

// From src/Rendering/0x004735C0_Renderer_SQProgramBuilderXML2_ParseRender.cpp
// FUNCTION: 0x004735C0
void Renderer::SQProgramBuilderXML2::ParseRender()
{
    int mode = 4;
    wchar_t *tok = wcstok(0, L" \t");
    int state = 0;
    if (tok != 0)
    {
        do
        {
            if (state == 4)
                return;
            switch (state)
            {
            case 0:
                if (_wcsicmp(tok, L"with") == 0)
                    state = 1;
                else
                    state = 2;
                break;
            case 2:
                SelectStage(0);
                mode = ((int(__thiscall *)(SQProgramBuilderXML2 *, unsigned short *)) &
                        ParseRenderMode)(this, (unsigned short *)tok);
                stage->SetRenderMode(mode);
                switch (mode)
                {
                case 2:
                    state = 3;
                    break;
                default:
                    state = 4;
                    break;
                }
                break;
            case 3:
                switch (mode)
                {
                case 2:
                    stage->passIndex = _wtoi(tok);
                    break;
                }
                state = 4;
                break;
            }
            if (state == 1)
            {
                tok = wcstok(0, L" \t");
                state = 2;
            }
            else if (state == 3)
            {
                tok = wcstok(0, L" \t");
            }
        } while (tok != 0);
        if (state == 4)
            return;
    }
    int local = 3;
    items.push_back(local);
    errorCode = 4;
}

// From
// src/Rendering/0x004736D0_Renderer_SQProgramBuilderXML2_ParseSpeedTree.cpp
// FUNCTION: 0x004736D0
void Renderer::SQProgramBuilderXML2::ParseSpeedTree()
{
    wchar_t *token = wcstok(0, L" \t");
    if (token != 0)
    {
        if (_wcsicmp(token, L"renderAllFadedTrees") == 0)
        {
            ISubmissionOperation *op =
                ((ISubmissionOperation * (__cdecl *)(int, ...)) & ISubmissionOperation::Create)(0xc);
            stage->AddOperation((unsigned int)op);
        }
    }
    else
    {
        int s = 3;
        items.push_back(s);
        errorCode = 4;
    }
}

// From src/Rendering/0x00473730_Renderer_SQProgramBuilderXML2_ParseShadows.cpp
// FUNCTION: 0x00473730
void Renderer::SQProgramBuilderXML2::ParseShadows()
{
    int v;
    wchar_t *tok = wcstok(0, L" \t");
    if (tok)
    {
        if (!_wcsicmp(tok, L"partitiongroup"))
        {
            tok = wcstok(0, L" \t");
            if (tok)
            {
                ISubmissionOperation *op = ((ISubmissionOperation * (__cdecl *)(int, ...)) &
                                            ISubmissionOperation::Create)(7, (void *)_wtoi(tok));
                ISubmissionOperation *op2 =
                    ((ISubmissionOperation * (__cdecl *)(int, ...)) & ISubmissionOperation::Create)(8);
                SelectStage(0);
                stage->AddOperation((unsigned int)op);
                stage->AddOperation((unsigned int)op2);
                return;
            }
            v = 3;
            items.push_back(v);
            errorCode = 3;
            return;
        }
        if (!_wcsicmp(tok, L"blurpartition"))
        {
            tok = wcstok(0, L" \t");
            int val = 0;
            if (tok)
                val = _wtoi(tok);
            ISubmissionOperation *op =
                ((ISubmissionOperation * (__cdecl *)(int, ...)) & ISubmissionOperation::Create)(9, (void *)val);
            SelectStage(0);
            stage->AddOperation((unsigned int)op);
            return;
        }
        if (!_wcsicmp(tok, L"bindbackbuffer"))
        {
            ISubmissionOperation *op =
                ((ISubmissionOperation * (__cdecl *)(int, ...)) & ISubmissionOperation::Create)(10);
            SelectStage(0);
            stage->AddOperation((unsigned int)op);
            return;
        }
        if (!_wcsicmp(tok, L"resetinvisiblecasters"))
        {
            ISubmissionOperation *op =
                ((ISubmissionOperation * (__cdecl *)(int, ...)) & ISubmissionOperation::Create)(11);
            SelectStage(0);
            stage->AddOperation((unsigned int)op);
            return;
        }
        v = 3;
        items.push_back(v);
        errorCode = 3;
        return;
    }
    v = 3;
    items.push_back(v);
    errorCode = 4;
}

// From
// src/Rendering/0x004738D0_Renderer_SQProgramBuilderXML2_ParseAffinityKind.cpp
// FUNCTION: 0x004738D0
void Renderer::SQProgramBuilderXML2::ParseAffinityKind(wchar_t *token, int *out)
{
    if (_wcsicmp(token, L"class") == 0)
    {
        *out = 1;
        return;
    }
    if (_wcsicmp(token, L"material") == 0)
    {
        *out = 3;
        return;
    }
    if (_wcsicmp(token, L"semantic") == 0)
    {
        *out = 4;
        return;
    }
    if (_wcsicmp(token, L"attribute") == 0)
    {
        *out = 2;
        return;
    }
    if (_wcsicmp(token, L"shadowcaster") == 0)
    {
        *out = 7;
        return;
    }
    if (_wcsicmp(token, L"invisibleshadowcaster") == 0)
    {
        *out = 8;
        return;
    }
    if (_wcsicmp(token, L"supportsmultipass") == 0)
    {
        *out = 9;
        return;
    }
    int v = 3;
    items.push_back(v);
    errorCode = 4;
    *out = 10;
}

// From src/Rendering/0x004739F0_Renderer_SQProgramBuilderXML2_ParseInclude.cpp
// FUNCTION: 0x004739F0
void Renderer::SQProgramBuilderXML2::ParseInclude(int arg)
{
    wchar_t *token = (wchar_t *)arg;
    if (arg == 0)
    {
        token = wcstok(0, L" \t");
    }
    int parseState = 0;
    AffinityDirective *directive = 0;
    arg = 10;
    this->text.Assign(L"include");
    if (token != 0)
    {
        do
        {
            if (parseState == 4)
                break;
            switch (parseState)
            {
            case 0:
                parseState = _wcsicmp(token, L"all");
                if (parseState == 0)
                {
                    directive = (AffinityDirective *)CreateAffinityDirective(0, 0);
                    parseState = 2;
                }
                else
                {
                    ParseAffinityKind(token, &arg);
                    if (arg == 10)
                    {
                        return;
                    }
                    parseState = 1;
                }
                break;
            case 1:
                directive = (AffinityDirective *)MakeAffinityDirective(arg, (unsigned short *)token);
                if (directive == 0)
                {
                    return;
                }
                parseState = 2;
                break;
            case 2:
                parseState = _wcsicmp(token, L"in");
                if (parseState != 0)
                {
                    arg = 3;
                    items.push_back(arg);
                    errorCode = 4;
                    return;
                }
                parseState = 3;
                break;
            case 3:
                SelectStage((unsigned short *)token);
                parseState = 4;
                break;
            }
            token = wcstok(0, L" \t");
        } while (token != 0);
    }
    if (directive == 0)
    {
        arg = 3;
        items.push_back(arg);
        errorCode = 4;
        return;
    }
    if (parseState == 2)
    {
        SelectStage(0);
        stage->AddAffinityDirective(directive);
    }
    else if (parseState == 4)
    {
        stage->AddAffinityDirective(directive);
    }
    else
    {
        arg = 3;
        items.push_back(arg);
        errorCode = 4;
    }
}

// From src/Rendering/0x00473B50_Renderer_SQProgramBuilderXML2_ParseExclude.cpp
// FUNCTION: 0x00473B50
void Renderer::SQProgramBuilderXML2::ParseExclude(int arg)
{
    int state = 0;
    ExclusionDirective *directive = 0;
    int kind = 10;
    wchar_t *s = (wchar_t *)arg;
    if (arg == 0)
    {
        s = wcstok(0, L" \t");
    }
    this->text.Assign(L"exclude");
    if (s != 0)
    {
        do
        {
            if (state == 2)
                goto LAB_end;
            switch (state)
            {
            case 0:
                if (_wcsicmp(s, L"all") == 0)
                {
                    directive = (ExclusionDirective *)CreateAffinityDirective(0, 0);
                    state = 2;
                }
                else
                {
                    ParseAffinityKind(s, &kind);
                    if (kind == 10)
                        return;
                    state = 1;
                }
                break;
            case 1:
                directive = (ExclusionDirective *)MakeAffinityDirective(kind, (unsigned short *)s);
                if (directive == 0)
                    return;
                state = 2;
                break;
            }
            s = wcstok(0, L" \t");
        } while (s != 0);
        if (state == 2)
        {
        LAB_end:
            if (directive == 0)
            {
                arg = 3;
                items.push_back(arg);
                errorCode = 4;
            }
            group->AddExclusion(directive);
            return;
        }
    }
    arg = 3;
    items.push_back(arg);
    errorCode = 4;
}

// From
// src/Rendering/0x00473C80_Renderer_SQProgramBuilderXML2_ParseInstruction.cpp
// FUNCTION: 0x00473C80
void Renderer::SQProgramBuilderXML2::ParseInstruction(unsigned short *text)
{
    wchar_t *string1 = wcstok((wchar_t *)text, L" \t");
    if (string1 != 0)
    {
        if (_wcsicmp(string1, L"include") == 0)
        {
            ParseInclude(0);
            return;
        }
        if (_wcsicmp(string1, L"exclude") == 0)
        {
            ParseExclude(0);
            return;
        }
        if (_wcsicmp(string1, L"except") == 0)
        {
            ParseExclude(0);
            return;
        }
        if (_wcsicmp(string1, L"force") == 0)
        {
            ParseForce(0);
            return;
        }
        if (_wcsicmp(string1, L"forcedraw") == 0)
        {
            ParseForceDraw();
            return;
        }
        if (_wcsicmp(string1, L"select") == 0)
        {
            ParseSelect();
            return;
        }
        if (_wcsicmp(string1, L"trigger") == 0)
        {
            ParseTrigger(0);
            return;
        }
        if (_wcsicmp(string1, L"sort") == 0)
        {
            ParseSort(0);
            return;
        }
        if (_wcsicmp(string1, L"depth") != 0)
        {
            if (_wcsicmp(string1, L"keep") == 0)
            {
                ParseKeepDepth();
                return;
            }
            if (_wcsicmp(string1, L"render") == 0)
            {
                ParseRender();
                return;
            }
            if (_wcsicmp(string1, L"effect") == 0)
            {
                ParseEffect(0);
                return;
            }
            if (_wcsicmp(string1, L"requires") == 0)
            {
                ParseRequires(0);
                return;
            }
            if (_wcsicmp(string1, L"shadows") == 0)
            {
                ParseShadows();
                return;
            }
            if (_wcsicmp(string1, L"speedtree") == 0)
            {
                ParseSpeedTree();
                return;
            }
            if (this->text.size() != 0)
            {
                if (_wcsicmp(this->text.c_str(), L"include") == 0)
                {
                    ParseInclude((int)string1);
                    return;
                }
                if (_wcsicmp(this->text.c_str(), L"exclude") == 0)
                {
                    ParseExclude((int)string1);
                    return;
                }
                if (_wcsicmp(this->text.c_str(), L"except") == 0)
                {
                    ParseExclude((int)string1);
                    return;
                }
                if (_wcsicmp(this->text.c_str(), L"effect") == 0)
                {
                    ParseEffect((unsigned short *)string1);
                    return;
                }
                if (_wcsicmp(this->text.c_str(), L"requires") == 0)
                {
                    ParseRequires((unsigned short *)string1);
                    return;
                }
            }
            else
            {
                text = (unsigned short *)3;
                items.push_back(*(int *)&text);
                errorCode = 4;
                return;
            }
        }
    }
}

// From src/Rendering/0x00473F60_Renderer_SQProgramBuilderXML2_CharacterData.cpp
// FUNCTION: 0x00473F60
void Renderer::SQProgramBuilderXML2::CharacterData(const wchar_t *text, int len)
{
    if (GetCurrentState() == 3)
        return;
    if (GetCurrentState() != 2)
        return;
    int i = 0;
    while (text[i] == L'\t' || text[i] == L'\n' || text[i] == L' ')
    {
        ++i;
        if (i >= len)
            return;
    }
    int count = (len - i) * 2;
    if (count >= 0x200)
    {
        len = 3;
        items.push_back(len);
        errorCode = 3;
        count = 0x1fe;
    }
    memcpy(s_characterData, text + i, count);
    s_characterData[count / 2] = 0;
    if (((bool(__thiscall *)(SQProgramBuilderXML2 *, wchar_t *)) & StripHashComment)(this, s_characterData) == true)
    {
        int n = ((int(__thiscall *)(SQProgramBuilderXML2 *, wchar_t *)) & SplitInstructions)(this, s_characterData);
        if (n > 0)
        {
            unsigned short *p = reinterpret_cast<unsigned short *>(s_instructionLines);
            int k = n;
            do
            {
                ParseInstruction(p);
                p += 0x200;
                k -= 1;
            } while (k != 0);
        }
    }
}

int Renderer::SQProgramBuilderXML2::s_instructionLines[0x1000];
wchar_t Renderer::SQProgramBuilderXML2::s_characterData[0x200];
