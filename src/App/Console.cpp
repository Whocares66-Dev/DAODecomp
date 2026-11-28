#include "Console/Console.h"
#include "CVirtualMachine.h"
#include "CCPlayer.h"
#include "CCModule.h"
#include "ECResMan/ResMan.h"

#include "Inventory.h"
#include "CCParty.h"
#include "CClientExoApp.h"
#include "GraphicsStructures/Font.h"
#include "Multithreading/ScopedLock.h"
#include "WideStringStream.h"
#include "Resources.h"
#include "Console/TemplateConsoleFunc.h"
#include <vector>
#include <string>

// The console name map erases its tree nodes out of line.
typedef WStringMap<Console::ConsoleFunc *>::Map ConsoleNameMap;
typedef ConsoleNameMap::_Mybase ConsoleNameTree;
template <> void ConsoleNameTree::_Erase(_Nodeptr);

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

static __forceinline wchar_t ConsoleCharAt(const ECBase::ECString &text, unsigned int i)
{
    unsigned int n = text.size();
    _ReadWriteBarrier();
    if (i > n)
        return 0;
    return text.c_str()[i];
}

static __forceinline const wchar_t *ConsoleText(const ECBase::ECString &text)
{
    const wchar_t *value = text.c_str();
    _ReadWriteBarrier();
    return value;
}

static __forceinline const wchar_t &CharAtSafe(const ECBase::ECString &s, unsigned int pos)
{
    if (pos <= s.length())
        return s[pos];
    return s[s.length()];
}

extern int DAT_00B190A4;
extern CVirtualMachine *g_pVirtualMachine;
extern const wchar_t DAT_00AF029C[];

static __forceinline void CallPrintAt(Console::Console *self, const ECBase::ECString &text, int row, int fromBottom,
                                      float seconds)
{
    self->PrintAt(const_cast<ECBase::ECString *>(&text), row, fromBottom, seconds);
}

namespace ECResMan
{
void __cdecl ReloadChangedResources(bool flag);
}

namespace Console
{
// FUNCTION: 0x00616A90
void *__cdecl Command_RefreshModuleResources()
{
    ECResMan::ReloadChangedResources(false);
    return (void *)L"Module Resources Refreshed";
}
} // namespace Console

namespace Console
{
// FUNCTION: 0x00616C70
unsigned short *__cdecl AddRecipe(unsigned short *args)
{
    static ECBase::ECString s_result;
    ((ECBase::ECString &)s_result).Assign(L"AddRecipe [recipe ID]");
    ECBase::ECString line((const wchar_t *)args);
    int recipe = ((ECBase::ECString *)&line)->WideToLongSigned();
    if (line != (const wchar_t *)0)
    {
        CCParty *party = g_clientExoApp->GetParty();
        if (party != 0 && party->inventory != 0)
        {
            party->inventory->LearnRecipe(recipe);
            ECBase::ECString::Format(&s_result, L"Added recipe %d", recipe);
        }
    }
    unsigned short *r = (unsigned short *)s_result.c_str();
    return r;
}
} // namespace Console

// FUNCTION: 0x00840B30
void Console::Console::ClearInput()
{
    unkF8.Assign(reinterpret_cast<const wchar_t *>(&DAT_00B190A4));
}

// FUNCTION: 0x00840B50
void Console::Console::EchoInput()
{
    if (unkEC != 0)
    {
        ECBase::ECString line(L">");
        line = line + unkF8;
        PrintAt(&line, 0, 0, s_lineDuration);
    }
}

// From src/App/0x00840D20_Console_Console_SetField_0x7C.cpp
// FUNCTION: 0x00840D20
void Console::Console::SetField_0x7C(int value)
{
    unk7C = value;
}

// From src/App/0x00840D30_Console_Console_SetFont.cpp
// FUNCTION: 0x00840D30
void Console::Console::SetFont(void *font)
{
    unk78 = font;
}

// FUNCTION: 0x00840D60
void Console::Console::SetViewportHeight(int height)
{
    static_cast<GraphicsStructures::Font *>(unk78)->SetSizeA(height);
}

// From src/App/0x00840D70_Console_Console_SetDisabled.cpp
// FUNCTION: 0x00840D70
void Console::Console::SetDisabled(bool disabled)
{
    unk138 = disabled;
}

// FUNCTION: 0x00840DB0
const ECBase::ECString &Console::Console::ExecuteStream(WideStringStream *stream, bool quiet)
{
    ECBase::ECString line;
    unsigned int lineNum = 3;
    while (!stream->AtEnd())
    {
        stream->GetLine(line);
        s_result = (line + L": ") + ExecuteCommand(line.c_str(), quiet);
        if (!quiet)
        {
            CallPrintAt(this, s_result.c_str(), (unsigned short)lineNum, 0, s_lineDuration);
        }
        ++lineNum;
    }
    s_result.Assign(L"Executed stream");
    return s_result;
}

static __forceinline const wchar_t &TraceChar(const ECBase::ECString &text, unsigned int index)
{
    if (!(index <= text.size()))
    {
        _invalid_parameter_noinfo();
    }
    return text.c_str()[index];
}

// FUNCTION: 0x00840FB0
bool __stdcall Console::Console::IsNotTraceCommand(const ECBase::ECString &text)
{
    unsigned n = text.size();
    unsigned i = 0;
    wchar_t c = TraceChar(text, 0);
    while (i < n)
    {
        if (c != L' ' && c != L'\t' && c != L'\n')
        {
            break;
        }
        ++i;
        if (i <= text.size())
        {
            c = TraceChar(text, i);
        }
        else
        {
            c = 0;
        }
    }
    if (n >= 5)
    {
        ECBase::ECString prefix = text.CheckedSubstring(0, 5);
        if (prefix == L"trace")
        {
            return false;
        }
    }
    return true;
}

// From src/App/0x00841160_Console_Console_PrintQueuedLines.cpp
// FUNCTION: 0x00841160
void Console::Console::PrintQueuedLines()
{
    int row = 2;
    unsigned int count = unkAC.size();
    unsigned int i = 0;
    unk140 = 1;
    if (count > 0)
    {
        do
        {
            {
                ECBase::ECString a(unkAC[i]);
                ECBase::ECString g =
                    ((ECBase::ECString(L" [") + a) + ECBase::ECString(L"] ")) + ExecuteCommand(a, true);
                row = row + PrintAt(&g, row, 1, s_lineFadeSeconds);
            }
            i = i + 1;
        } while (i < count);
    }
    unk140 = 0;
}

// FUNCTION: 0x008413A0
void Console::Console::PrintCompletions()
{
    unsigned int i = 0;
    unsigned int n = 5;
    if (unkDC.InlineSize() < n)
    {
        n = unkDC.InlineSize();
        unkF0 = 0;
        if (n <= i)
            return;
    }
    do
    {
        unsigned int count = unkDC.InlineSize();
        unsigned int index = static_cast<unsigned int>(unkF0) % count;
        unkF0 = index;
        PrintAt(const_cast<ECBase::ECString *>(&(*unkDC.GetOrDefault(index))->vf0C()), i + 2, 0, s_lineDuration);
        ++unkF0;
        ++i;
    } while (i < n);
}

// From src/App/0x00841480_Console_Console_ExtendToCommonPrefix.cpp
// FUNCTION: 0x00841480
void Console::Console::ExtendToCommonPrefix()
{
    unsigned int pos = (unsigned int)unkF8.length();
    unsigned int r = (unsigned int)unkF8.find_last_of(L" \t\n", pos);
    if (r != (unsigned int)-1)
        pos += (unsigned int)-1 - r;
    bool more = true;
    do
    {
        unsigned int i = 0;
        wchar_t c = 0;
        unsigned int n = unkDC.InlineSize();
        for (i = 0; i < n; ++i)
        {
            const ECBase::ECString &s = unkDC[i]->vf0C();
            if (s.length() <= pos)
            {
                more = false;
                break;
            }
            if (i == 0)
                c = CharAtSafe(s, pos);
            if (CharAtSafe(s, pos) != c)
            {
                more = false;
                break;
            }
        }
        if (more)
        {
            wchar_t buf[2];
            buf[0] = c;
            buf[1] = 0;
            unkF8 = unkF8 + ECBase::ECString(buf);
        }
        ++pos;
    } while (more);
}

// FUNCTION: 0x00841FD0
template <> void WStringMap<Console::ConsoleFunc *>::ClearAndDeleteValues()
{
    Map &entries = map;
    for (Map::iterator it = entries.begin(); it != entries.end(); ++it)
    {
        delete it->second;
    }
    entries.clear();
}

// FUNCTION: 0x00842460
const ECBase::ECString &Console::Console::RunCommandWithoutArguments(const ECBase::ECString &line, bool quiet)
{
    if (line.empty())
    {
        s_result.Assign(L"");
    }
    else
    {
        ECBase::ECString work(ExpandNestedCommands(line));
        unsigned int cursor = work.find_first_not_of(L" \t\n", 0);
        unsigned int pos = cursor;
        cursor += work.find_first_of(L" \t\n", cursor) - pos;
        unsigned int len = cursor - pos;
        ECBase::ECString name(work.CheckedSubstring(pos, len));
        ConsoleFunc *command = nameMap.GetOrDefault(name.ToLowerAscii());
        if (command == 0)
        {
            s_result.Assign(L"");
        }
        else
        {
            s_result = *static_cast<const ECBase::ECString *>(command->ExecuteNoArguments());
            if (!quiet)
            {
                PrintAt(&s_result, 1, 0, s_lineDuration);
            }
        }
    }
    return s_result;
}

// PrintAt inlines the engine array destructor and calls the vector destructor.
template <> std::vector<ECBase::ECString>::~vector();
template <> inline ECBase::ECDynArray<ECBase::ECString>::~ECDynArray()
{
}

static __forceinline unsigned int ConsoleLineCount(const ECBase::ECDynArray<ECBase::ECString> &lines)
{
    const ECBase::ECString *first = lines.RawFirst();
    if (first == 0)
        return 0;
    return static_cast<unsigned int>(lines.RawLast() - first);
}

// FUNCTION: 0x00842E60
bool Console::Console::AddFunction(ConsoleFunc *func, const ECBase::ECString &name)
{
    ECBase::ECString key;
    name.ToLowerAscii(key);
    return nameMap.Insert(key, func);
}

// FUNCTION: 0x008431A0
int Console::Console::PrintAt(ECBase::ECString *text, int row, int fromBottom, float seconds)
{
    if (text->empty())
        return 0;

    ECBase::ECDynArray<ECBase::ECString> lines(0);
    unsigned int start = 0;
    unsigned int i = 0;
    for (;;)
    {
        if (ConsoleCharAt(*text, i) == L'\n' || ConsoleCharAt(*text, i) == 0)
        {
            static ECBase::ECString s_line;
            s_line = text->CheckedSubstring(start, i - start + 1);
            lines.push_back(s_line);
            start = i + 1;
        }
        if (ConsoleCharAt(*text, i) == 0)
            break;
        ++i;
    }

    Map<int, void *> *rows;
    if (fromBottom == 0)
    {
        rows = &treeA;
    }
    else
    {
        rows = &treeB;
        row = row - 1 + ConsoleLineCount(lines);
    }

    unsigned int k = 0;
    for (;;)
    {
        if (k >= ConsoleLineCount(lines))
        {
            break;
        }
        ConsoleString *line = static_cast<ConsoleString *>(rows->entries[row]);
        if (line != 0)
        {
            line->SetText(ConsoleText(lines[k]));
            line->vf14(seconds);
        }
        else
        {
            line = new ConsoleString(ConsoleText(lines[k]), seconds);
            rows->entries[row] = line;
        }
        if (fromBottom == 0)
        {
            ++row;
        }
        else
        {
            --row;
        }
        ++k;
    }
    return ConsoleLineCount(lines);
}

// Update calls both empty() instantiations out of line.
template <> bool std::vector<ECBase::ECString>::empty() const;
template <> bool std::vector<Console::ConsoleString *>::empty() const;

static __forceinline void BeginStrings(Map<int, void *> &strings, Map<int, void *>::Iterator &it)
{
    if (strings.entries.size() == 0)
    {
        it.valid = false;
    }
    else
    {
        it.it = strings.entries.begin();
        it.valid = true;
    }
}

// FUNCTION: 0x008435F0
void Console::Console::ExpireStrings()
{
    if (unk114 == 0)
    {
        unk114 = new EC::ITimer();
        unk114->Update(0.0f);
    }
    unk114->Update(0.0f);
    float dt = unk114->GetDeltaSeconds();

    Map<int, void *>::Iterator it;
    BeginStrings(treeA, it);
    while (it.valid)
    {
        ConsoleString *s = (ConsoleString *)treeA.Value(it);
        if (s != 0 && !s->Update(dt))
        {
            delete s;
            int key = treeA.Key(it);
            treeA.entries[key] = 0;
        }
        treeA.Next(it);
    }

    treeB.Begin(it);
    while (it.valid)
    {
        ConsoleString *s = (ConsoleString *)treeB.Value(it);
        if (s != 0 && !s->Update(dt))
        {
            delete s;
            int key = treeB.Key(it);
            treeB.entries[key] = 0;
        }
        treeB.Next(it);
    }

    for (unsigned int i = 0; i < unk58.size(); ++i)
    {
        ConsoleString *s = unk58[i];
        if (s != 0 && !s->Update(dt))
        {
            void *data = unk68[i];
            unk68.RemoveAt(i);
            unk58.RemoveAt(i);
            ::operator delete(data);
            delete s;
        }
    }
}

// FUNCTION: 0x00843930
void Console::Console::Update()
{
    Multithreading::ScopedLock lock(&unk118, false);
    lock.Lock(-1);
    if (unk138 == 0)
    {
        if (unkAC.empty() && treeA.entries.size() == 0 && treeB.entries.size() == 0)
        {
            if (unk58.empty() && unkEC == 0)
                return;
        }
        PrintQueuedLines();
        EchoInput();
        DrawStrings();
        ExpireStrings();
    }
}

// FUNCTION: 0x00843A00
void Console::Console::FindMatchingFunctions(ECBase::ECString *prefix)
{
    unsigned int n = prefix->size();
    unkDC.Clear(false);
    ConsoleFunc *func = 0;
    WStringMap<ConsoleFunc *>::Iterator iter;
    nameMap.Begin(iter);
    if (iter.valid)
    {
        do
        {
            func = nameMap.Value(iter);
            if (func != 0)
            {
                ECBase::ECString &name = const_cast<ECBase::ECString &>(func->vf0C());
                if (name.PrefixEqualsNoCase(prefix, n) == true)
                {
                    unkDC.push_back(func);
                }
            }
            nameMap.Next(iter);
        } while (iter.valid);
    }
}

// FUNCTION: 0x00843AF0
void *Console::Console::GetMatchingNames(void *prefix)
{
    Console *self = this;
    int count;
    FindMatchingFunctions((ECBase::ECString *)(prefix));
    unkCC.Clear(false);
    count = self->unkDC.size();
    for (unsigned i = 0; (int)i < count; ++i)
    {
        ConsoleFunc **p = (ConsoleFunc **)self->unkDC.GetOrDefault(i);
        const ECBase::ECString &value = (*p)->vf0C();
        unkCC.push_back(value);
    }
    return &unkCC;
}

// FUNCTION: 0x00843B80
void Console::Console::AutoComplete()
{
    if (!unkED)
    {
        unkF0 = 0;
        ECBase::ECString word(unkF8);
        unsigned int length = word.length();
        unsigned int pos = word.find_last_of(L" \t\n[]", length) + 1;
        if (pos == length)
            return;

        word = word.CheckedSubstring(pos, length - pos);
        FindMatchingFunctions(&word);
        if (unkDC.InlineSize() == 1)
        {
            unkF8 = unkF8.CheckedSubstring(0, pos);
            unkF8 = (unkF8 + (*static_cast<ConsoleFunc **>(unkDC.At(0)))->vf0C()) + ECBase::ECString(L" ");
        }
        else if (unkDC.InlineSize() > 1)
        {
            ExtendToCommonPrefix();
        }
    }
    unkED = 1;
    if (unkDC.InlineSize() == 1)
        RunCommandWithoutArguments(unkF8, false);
    if (unkDC.InlineSize() > 1)
        PrintCompletions();
}

// FUNCTION: 0x00843DF0
void Console::Console::SetOpen(unsigned char open)
{
    unkEC = open;
    if (open == 1)
    {
        ClearInput();
        unkEE = 0;
        unkF4 = (int)unkBC.size();
        return;
    }
    if (unkF8.size() > 0)
    {
        unkBC.push_back(unkF8);
    }
}

// From src/App/0x00843F90_Console_Console_Console.cpp
// FUNCTION: 0x00843F90
Console::Console::Console()
    : nameMap(0), unk58(0), unk68(0), unk80(ECBase::ECString()), unkAC(0), unkBC(0), unkCC(0), unkDC(0), unk118(true, 0)
{
    unkEC = 0;
    unkEE = 0;
    unkED = 0;
    unkF0 = 0;
    unkF4 = 0;
    unk138 = 0;
    unk114 = 0;
    unk13C = 0;
    unk140 = 0;
}

// From src/App/0x00844120_Console_Console_vfunction14.cpp
// FUNCTION: 0x00844120
void Console::Console::vfunction14(int value)
{
    this->unk13C = value;
}

// FUNCTION: 0x008442B0
void Console::Console::HandleCharacter(unsigned short ch)
{
    unsigned int n = unkF8.size();
    switch (ch)
    {
    case 8:
        if (n > 0)
            unkF8 = unkF8.CheckedSubstring(0, n - 1);
        break;
    case 10:
    case 13:
        ExecuteCommand(unkF8, false);
        SetOpen(0);
        break;
    case 9:
        AutoComplete();
        return;
    default: {
        wchar_t text[2] = {ch, 0};
        unkF8 = unkF8 + ECBase::ECString(text);
        break;
    }
    }
    unkED = 0;
}

// From src/App/0x008445D0_Console_Console_Get.cpp
// FUNCTION: 0x008445D0
void *Console::Console::Get()
{
    static ::Console::Console s_instance;
    return &s_instance;
}

extern const wchar_t DAT_00AF0CA4[];
extern const wchar_t DAT_00B2B224[];
extern const wchar_t DAT_00B2B22C[];
extern const wchar_t DAT_00B2B1F0[];
extern const wchar_t DAT_00B2B1B8[];
extern int DAT_00AF046C;

typedef const wchar_t *(*WideCommand)(const wchar_t *);

namespace Console
{
// FUNCTION: 0x00844640
const wchar_t *ExecuteFile(const wchar_t *args)
{
    bool quiet;
    ECBase::ECString src(args);
    ECBase::ECDynArray<ECBase::ECString> parts(0);
    src.Split((void *)DAT_00AF0CA4, &parts);
    {
        unsigned int n = parts.size();
        if (n != 0)
        {
            ECBase::ECString name(parts[0]);
            name.append(DAT_00B2B22C);
            quiet = false;
            if (parts.size() > 1)
            {
                ECBase::ECString arg(*static_cast<ECBase::ECString *>(parts.At(1)));
                if (arg == DAT_00B2B224)
                {
                    quiet = true;
                }
            }
            Resources res = Resources::Find(&name, DAT_00AF046C);
            if (res.resource != 0)
            {
                ECBase::ECString text((const char *)res.Data(), res.Size());
                WideStringStream ss;
                ss.ResetWideStringStream(text);
                static_cast<Console *>(Console::Get())->ExecuteStream(&ss, quiet);
                return DAT_00B2B1F0;
            }
        }
    }
    return DAT_00B2B1B8;
}

} // namespace Console

namespace Console
{
// FUNCTION: 0x00844920
bool AddTemplateFunction(const wchar_t *(*func)(const wchar_t *), const ECBase::ECString &name)
{
    Console *console = static_cast<Console *>(Console::Get());
    typedef const wchar_t *(*Command)(const wchar_t *);
    ConsoleFunc *command = static_cast<ConsoleFunc *>(
        TemplateConsoleFunc<Command>::Create(reinterpret_cast<const wchar_t *>(&name), func));
    bool added = console->AddFunction(command, name);
    if (!added)
        delete command;
    return added;
}
} // namespace Console

// FUNCTION: 0x00844BC0
bool Console::ConsoleString::Update(float dt)
{
    unk20 = unk20 - dt;
    if (str.empty())
    {
        return false;
    }
    UpdateColor();
    if (unk20 < 0.0f)
    {
        return false;
    }
    return true;
}

namespace Console
{

// FUNCTION: 0x00844BF0
template <> void *TemplateConsoleFunc<WideCommand>::ExecuteNoArguments()
{
    s_result.Assign(L"");
    return &s_result;
}

// FUNCTION: 0x00844CB0
template <>
TemplateConsoleFunc<WideCommand>::TemplateConsoleFunc(const ECBase::ECString &name, WideCommand function, bool flag)
    : ConsoleFunc(name)
{
    this->flag = flag;
    this->function = function;
}

// FUNCTION: 0x00844D10
template <> void *TemplateConsoleFunc<WideCommand>::Create(const wchar_t *name, WideCommand function)
{
    // The factory's name argument points to the engine string passed to
    // AddFunction.
    const ECBase::ECString &commandName = *reinterpret_cast<const ECBase::ECString *>(name);
    return new TemplateConsoleFunc(commandName, function, false);
}

// FUNCTION: 0x00844D80
template <> void *TemplateConsoleFunc<WideCommand>::Execute(void *args)
{
    ECBase::ECString &arguments = *static_cast<ECBase::ECString *>(args);
    ECBase::ECString qualifiedName;
    qualifiedName = vf0C() + L"." + arguments;
    const wchar_t *result = function(arguments.c_str());
    if (result == 0)
    {
        s_result = ECBase::ECString(L"");
    }
    else
    {
        s_result.Assign(result);
    }
    return &s_result;
}
} // namespace Console

// From src/App/0x00843E70_Console_Console_BindKey.cpp
// FUNCTION: 0x00843E70
bool Console::Console::BindKey(unsigned short key, const ECBase::ECString &command)
{
    if (command.size() == 0)
        return false;
    if (KeyBindings()[key].size() != 0)
        return false;
    KeyBindings()[key] = command;
    return true;
}

// From src/App/0x00843EC0_Console_Console_UnbindKey.cpp
// FUNCTION: 0x00843EC0
bool Console::Console::UnbindKey(unsigned short key)
{
    if (KeyBindings()[key].size() == 0)
        return false;
    KeyBindings()[key].Assign(L"");
    return true;
}

// From src/App/0x00841BF0_Console_Console_RemoveMessage.cpp
// FUNCTION: 0x00841BF0
void Console::Console::RemoveMessage(int id)
{
    for (unsigned int index = 0; index < unk58.InlineSize(); ++index)
    {
        if (unk58[index]->vf10() != id)
            continue;
        ::operator delete(unk68[index]);
        ConsoleString *s = unk58[index];
        if (s != 0)
            delete s;
        unk68.RemoveAt(index);
        unk58.RemoveAt(index);
    }
}

namespace
{
// A message's screen position, owned by unk68.
struct MessagePosition
{
    int x;
    int y;
    MessagePosition(int a, int b)
    {
        x = a;
        y = b;
    }
};
} // namespace

// A value parameter supplies the insertion slot; keep the result pointer across
// vector calls.
static __forceinline int StoreMessage(Console::Console *console, Console::ConsoleString *s, int x, int y,
                                      float &seconds)
{
    Console::ConsoleString *saved = s;
    MessagePosition *p = new MessagePosition(x, y);
    *(unsigned int *)&seconds = (unsigned int)p;
    Multithreading::ScopedLock lock(&console->unk118, false);
    lock.Lock(-1);
    reinterpret_cast<std::vector<unsigned int> *>(&console->unk58)->push_back((unsigned int &)s);
    reinterpret_cast<std::vector<unsigned int> *>(&console->unk68)->push_back((unsigned int &)seconds);
    lock.Unlock();
    return saved->vf10();
}

// From src/App/0x008434C0_Console_Console_AddMessage.cpp
// FUNCTION: 0x008434C0
int Console::Console::AddMessage(const ECBase::ECString &text, int x, int y, float seconds)
{
    if (text.empty())
        return -1;
    ConsoleString *s = new ConsoleString(text.c_str(), seconds);
    return StoreMessage(this, s, x, y, seconds);
}

extern unsigned short DAT_00AF02C0;

// From src/App/0x00844420_Console_Console_OnCharacter.cpp
// FUNCTION: 0x00844420
void *Console::Console::OnCharacter(unsigned short ch)
{
    Multithreading::ScopedLock lock(&unk118, false);
    lock.Lock(-1);
    if (unkEC == 0)
    {
        if (ch == DAT_00AF02C0)
        {
            SetOpen(1);
        }
        else
        {
            ECBase::ECString binding(KeyBindings()[ch]);
            {
                ECBase::ECString cmd(binding.c_str());
                s_result = ExecuteCommand(cmd, false);
            }
            {
                ECBase::ECString out(s_result.c_str());
                PrintAt(&out, 1, 0, s_lineDuration);
            }
            lock.Unlock();
            return &s_result;
        }
    }
    else
    {
        HandleCharacter(ch);
    }
    s_result.Assign(L"");
    lock.Unlock();
    return &s_result;
}

namespace Console
{
// FUNCTION: 0x006D8130
const wchar_t *__cdecl Command_RunScript(const wchar_t *commandLine)
{
    if (g_clientExoApp == 0 || g_clientExoApp->player == 0)
        return L"FAILURE";
    if (g_clientExoApp->GetModule() == 0)
        return L"FAILURE";
    if (reinterpret_cast<CCModule *>(g_clientExoApp->GetModule()->vf1C()) == 0)
        return L"FAILURE";
    if (&reinterpret_cast<CCModule *>(g_clientExoApp->GetModule()->vf1C())->variableTable == 0)
        return L"FAILURE";
    {
        ECBase::ECString cmd(commandLine);
        ECBase::ECString script;
        unsigned firstSeparator = cmd.find_first_of(DAT_00AF029C, 0);
        if (firstSeparator != ECBase::ECString::npos)
        {
            script = cmd.CheckedSubstring(0, firstSeparator);
        }
        else
        {
            script = cmd;
        }
        if (!ECResMan::Manager()->HasResource(script + L".ncs"))
        {
            return L"Failure: No such script";
        }
        ECBase::ECString args;
        ECBase::ECString spare;
        unsigned pos = cmd.find_first_of(DAT_00AF029C, firstSeparator);
        if (pos != ECBase::ECString::npos)
        {
            script = cmd.CheckedSubstring(0, pos);
        }
        else
        {
            pos = 0;
            script = cmd;
        }
        unsigned argumentStart;
        if (pos < cmd.size() && (argumentStart = cmd.find_first_not_of(DAT_00AF029C, pos)) != ECBase::ECString::npos)
        {
            args = cmd.CheckedSubstring(argumentStart, cmd.size() - argumentStart);
        }
        else
        {
            args.Assign(L"");
        }
        unsigned objectId = g_clientExoApp->player->controlledId;
        CCModule *module = reinterpret_cast<CCModule *>(g_clientExoApp->GetModule()->vf1C());
        ScriptVariableTable *variables = &module->variableTable;
        if (variables != 0)
        {
            ScriptVariableKey key;
            key.mode = 0xf;
            variables->ForScript_SetLocalString(&key, &args, 0, true);
        }
        g_pVirtualMachine->RunScript(&script, objectId, objectId != 0xffffffff, -1);
        return L"Success";
    }
}
} // namespace Console
