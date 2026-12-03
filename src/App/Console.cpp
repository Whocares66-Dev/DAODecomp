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
// The int-keyed maps clear out of line (0x007F93A0).
template __declspec(noinline) void Map<int, void *>::Tree::_Mybase::clear();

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

extern const int DAT_00B190A4;
extern const wchar_t g_consoleLineBreak[];   // "["
extern const wchar_t g_consolePromptDelim[]; // "]"
extern CVirtualMachine *g_pVirtualMachine;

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
    inputLine.Assign(reinterpret_cast<const wchar_t *>(&DAT_00B190A4));
}

// FUNCTION: 0x00840B50
void Console::Console::EchoInput()
{
    if (isOpen != 0)
    {
        ECBase::ECString line(L">");
        line = line + inputLine;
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
    this->font = font;
}

// FUNCTION: 0x00840D60
void Console::Console::SetViewportHeight(int height)
{
    static_cast<GraphicsStructures::Font *>(font)->SetSizeA(height);
}

// From src/App/0x00840D70_Console_Console_SetDisabled.cpp
// FUNCTION: 0x00840D70
void Console::Console::SetDisabled(bool disabled)
{
    this->disabled = disabled;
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
bool Console::Console::IsNotTraceCommand(const ECBase::ECString &text)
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
    unsigned int count = queuedLines.size();
    unsigned int i = 0;
    printingQueuedLines = 1;
    if (count > 0)
    {
        do
        {
            {
                ECBase::ECString a(queuedLines[i]);
                ECBase::ECString g =
                    ((ECBase::ECString(L" [") + a) + ECBase::ECString(L"] ")) + ExecuteCommand(a, true);
                row = row + PrintAt(&g, row, 1, s_lineFadeSeconds);
            }
            i = i + 1;
        } while (i < count);
    }
    printingQueuedLines = 0;
}

// FUNCTION: 0x008413A0
void Console::Console::PrintCompletions()
{
    unsigned int i = 0;
    unsigned int n = 5;
    if (matchingFunctions.InlineSize() < n)
    {
        n = matchingFunctions.InlineSize();
        completionIndex = 0;
        if (n <= i)
            return;
    }
    do
    {
        unsigned int count = matchingFunctions.InlineSize();
        unsigned int index = static_cast<unsigned int>(completionIndex) % count;
        completionIndex = index;
        PrintAt(const_cast<ECBase::ECString *>(&(*matchingFunctions.GetOrDefault(index))->vf0C()), i + 2, 0,
                s_lineDuration);
        ++completionIndex;
        ++i;
    } while (i < n);
}

// From src/App/0x00841480_Console_Console_ExtendToCommonPrefix.cpp
// FUNCTION: 0x00841480
void Console::Console::ExtendToCommonPrefix()
{
    unsigned int pos = (unsigned int)inputLine.length();
    unsigned int r = (unsigned int)inputLine.find_last_of(L" \t\n", pos);
    if (r != (unsigned int)-1)
        pos += (unsigned int)-1 - r;
    bool more = true;
    do
    {
        unsigned int i = 0;
        wchar_t c = 0;
        unsigned int n = matchingFunctions.InlineSize();
        for (i = 0; i < n; ++i)
        {
            const ECBase::ECString &s = matchingFunctions[i]->vf0C();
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
            inputLine = inputLine + ECBase::ECString(buf);
        }
        ++pos;
    } while (more);
}

static __forceinline const wchar_t &ClampedCharacter(const ECBase::ECString &text, unsigned index)
{
    if (index <= text.size())
        return text.c_str()[index];
    return text.c_str()[text.size()];
}

static __forceinline wchar_t ScanCharacter(const ECBase::ECString &text, unsigned index)
{
    if (index <= text.size())
        return text[index];
    return 0;
}

static __forceinline void TrimCommand(ECBase::ECString &text)
{
    unsigned last = text.size() - 1;
    if (ClampedCharacter(text, last) == L'\r' || ClampedCharacter(text, last) == L'\n')
        text = text.CheckedSubstring(0, last);
}

// FUNCTION: 0x00841660
const ECBase::ECString &Console::Console::ExpandNestedCommands(const ECBase::ECString &text)
{
    s_result.Assign(L"");
    ECBase::ECString output;
    if (!text.empty())
    {
        if (!IsNotTraceCommand(text))
        {
            s_result = text;
            TrimCommand(s_result);
            return s_result;
        }

        unsigned length = text.size();
        unsigned open = 0;
        unsigned close = 0;
        unsigned start = 0;
        for (; open < length; ++open)
        {
            if (ScanCharacter(text, open) == g_consoleLineBreak[0])
            {
                for (; close < length; ++close)
                {
                    if (ScanCharacter(text, close) == g_consolePromptDelim[0])
                    {
                        ECBase::ECString prefix = text.CheckedSubstring(start, open - start);
                        output = output + prefix + ECBase::ECString(L" ");

                        ECBase::ECString nested = text.CheckedSubstring(open + 1, close - open - 1);
                        ECBase::ECString expanded = ExpandNestedCommands(nested);
                        if (expanded.size() > 0)
                        {
                            ECBase::ECString value = ExecuteCommand(expanded, true) + L" ";
                            output = output + value;
                        }
                        start = close + 1;
                        break;
                    }
                }
                open = close;
            }
        }

        ECBase::ECString tail = text.CheckedSubstring(start, ECBase::ECString::npos);
        output = output + tail;
        s_result = output;
        TrimCommand(s_result);
    }
    return s_result;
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

static __forceinline unsigned FindWordLength(const ECBase::ECString &text, unsigned start)
{
    return text.find_first_of(L" \t\n", start) - start;
}

// FUNCTION: 0x008425C0
const ECBase::ECString &Console::Console::ExecuteCommand(const ECBase::ECString &line, bool quiet)
{
    if (line.empty())
    {
        s_result.Assign(L"");
    }
    else
    {
        ECBase::ECString work(ExpandNestedCommands(line));
        unsigned end = work.find_first_not_of(L" \t\n", 0);
        const unsigned start = end;
        end += FindWordLength(work, end);
        ECBase::ECString name(work.CheckedSubstring(start, end - start));

        ECBase::ECString args;
        unsigned argStart;
        if (end < work.size() && (argStart = work.find_first_not_of(L" \t\n", end)) != ECBase::ECString::npos)
        {
            args = work.CheckedSubstring(argStart, work.size() - argStart);
        }
        else
        {
            args.Assign(L"");
        }

        ConsoleFunc *command = nameMap.GetOrDefault(name.ToLowerAscii());
        if (command == 0)
        {
            s_result.Assign(L"");
            if (quiet)
            {
                return s_result;
            }
            s_result = (ECBase::ECString(L"ERROR: Cannot execute function \"") + ECBase::ECString(line)) +
                       ECBase::ECString(L"\"");
            CallPrintAt(this, s_result.c_str(), 1, 0, s_lineDuration);
            return s_result;
        }
        s_result = *static_cast<const ECBase::ECString *>(command->Execute(&args));
        if (!quiet)
        {
            PrintAt(&s_result, 1, 0, s_lineDuration);
        }
    }
    return s_result;
}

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
            line->SetTimeToLive(seconds);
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
template __declspec(noinline) bool std::vector<ECBase::ECString>::empty() const;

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
    if (timer == 0)
    {
        timer = new EC::ITimer();
        timer->Update(0.0f);
    }
    timer->Update(0.0f);
    float dt = timer->GetDeltaSeconds();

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

    for (unsigned int i = 0; i < messages.size(); ++i)
    {
        ConsoleString *s = messages[i];
        if (s != 0 && !s->Update(dt))
        {
            void *data = messagePositions[i];
            messagePositions.RemoveAt(i);
            messages.RemoveAt(i);
            ::operator delete(data);
            delete s;
        }
    }
}

// FUNCTION: 0x00843930
void Console::Console::Update()
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    if (disabled == 0)
    {
        if (queuedLines.empty() && treeA.entries.size() == 0 && treeB.entries.size() == 0)
        {
            if (messages.empty() && isOpen == 0)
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
    matchingFunctions.Clear(false);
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
                    matchingFunctions.push_back(func);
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
    matchingNames.Clear(false);
    count = self->matchingFunctions.size();
    for (unsigned i = 0; (int)i < count; ++i)
    {
        ConsoleFunc **p = (ConsoleFunc **)self->matchingFunctions.GetOrDefault(i);
        const ECBase::ECString &value = (*p)->vf0C();
        matchingNames.push_back(value);
    }
    return &matchingNames;
}

// FUNCTION: 0x00843B80
void Console::Console::AutoComplete()
{
    if (!completionStarted)
    {
        completionIndex = 0;
        ECBase::ECString word(inputLine);
        unsigned int length = word.length();
        unsigned int pos = word.find_last_of(L" \t\n[]", length) + 1;
        if (pos == length)
            return;

        word = word.CheckedSubstring(pos, length - pos);
        FindMatchingFunctions(&word);
        if (matchingFunctions.InlineSize() == 1)
        {
            inputLine = inputLine.CheckedSubstring(0, pos);
            inputLine =
                (inputLine + (*static_cast<ConsoleFunc **>(matchingFunctions.At(0)))->vf0C()) + ECBase::ECString(L" ");
        }
        else if (matchingFunctions.InlineSize() > 1)
        {
            ExtendToCommonPrefix();
        }
    }
    completionStarted = 1;
    if (matchingFunctions.InlineSize() == 1)
        RunCommandWithoutArguments(inputLine, false);
    if (matchingFunctions.InlineSize() > 1)
        PrintCompletions();
}

// FUNCTION: 0x00843DF0
void Console::Console::SetOpen(unsigned char open)
{
    isOpen = open;
    if (open == 1)
    {
        ClearInput();
        unkEE = 0;
        historyIndex = (int)history.size();
        return;
    }
    if (inputLine.size() > 0)
    {
        history.push_back(inputLine);
    }
}

// From src/App/0x00843F90_Console_Console_Console.cpp
// FUNCTION: 0x00840B00 Console::IConsole::~IConsole

// FUNCTION: 0x00843F90
Console::Console::Console()
    : nameMap(0), messages(0), messagePositions(0), keyBindingTable(ECBase::ECString()), queuedLines(0), history(0),
      matchingNames(0), matchingFunctions(0), mutex(true, 0)
{
    isOpen = 0;
    unkEE = 0;
    completionStarted = 0;
    completionIndex = 0;
    historyIndex = 0;
    disabled = 0;
    timer = 0;
    modeFlag = 0;
    printingQueuedLines = 0;
}

// FUNCTION: 0x00844130
Console::Console::~Console()
{
    nameMap.ClearAndDeleteValues();
    treeA.entries.clear();
    treeB.entries.clear();
    messages.DeleteAll(false);
    messagePositions.DeleteAll(false);
    if (timer != 0)
    {
        delete timer;
        timer = 0;
    }
}

// From src/App/0x00844120_Console_Console_vfunction14.cpp
// FUNCTION: 0x00844120
void Console::Console::vfunction14(int value)
{
    this->modeFlag = value;
}

// FUNCTION: 0x008442B0
void Console::Console::HandleCharacter(unsigned short ch)
{
    unsigned int n = inputLine.size();
    switch (ch)
    {
    case 8:
        if (n > 0)
            inputLine = inputLine.CheckedSubstring(0, n - 1);
        break;
    case 10:
    case 13:
        ExecuteCommand(inputLine, false);
        SetOpen(0);
        break;
    case 9:
        AutoComplete();
        return;
    default: {
        wchar_t text[2] = {ch, 0};
        inputLine = inputLine + ECBase::ECString(text);
        break;
    }
    }
    completionStarted = 0;
}

// From src/App/0x008445D0_Console_Console_Get.cpp
// FUNCTION: 0x008445D0
void *Console::Console::Get()
{
    static ::Console::Console s_instance;
    return &s_instance;
}

extern const unsigned int DAT_00AF046C;

typedef const wchar_t *(*WideCommand)(const wchar_t *);

namespace Console
{
// FUNCTION: 0x00844640
const wchar_t *ExecuteFile(const wchar_t *args)
{
    bool quiet;
    ECBase::ECString src(args);
    ECBase::ECDynArray<ECBase::ECString> parts(0);
    src.Split((void *)L" ", &parts);
    {
        unsigned int n = parts.size();
        if (n != 0)
        {
            ECBase::ECString name(parts[0]);
            name.append(L".cns");
            quiet = false;
            if (parts.size() > 1)
            {
                ECBase::ECString arg(*static_cast<ECBase::ECString *>(parts.At(1)));
                if (arg == L"-q")
                {
                    quiet = true;
                }
            }
            Resources res = Resources::Find(name, DAT_00AF046C);
            if (res.resource != 0)
            {
                ECBase::ECString text((const char *)res.Data(), res.Size());
                WideStringStream ss;
                ss.ResetWideStringStream(text);
                static_cast<Console *>(Console::Get())->ExecuteStream(&ss, quiet);
                return L"Attempted to execute file";
            }
        }
    }
    return L"Couldn't load console file.";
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
    remainingSeconds = remainingSeconds - dt;
    if (str.empty())
    {
        return false;
    }
    UpdateColor();
    if (remainingSeconds < 0.0f)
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
    for (unsigned int index = 0; index < messages.InlineSize(); ++index)
    {
        if (messages[index]->GetId() != id)
            continue;
        ::operator delete(messagePositions[index]);
        ConsoleString *s = messages[index];
        if (s != 0)
            delete s;
        messagePositions.RemoveAt(index);
        messages.RemoveAt(index);
    }
}

// A value parameter supplies the insertion slot; keep the result pointer across
// vector calls.
static __forceinline int StoreMessage(Console::Console *console, Console::ConsoleString *s, int x, int y,
                                      float &seconds)
{
    Console::ConsoleString *saved = s;
    Console::MessagePosition *p = new Console::MessagePosition(x, y);
    *(unsigned int *)&seconds = (unsigned int)p;
    Multithreading::ScopedLock lock(&console->mutex, false);
    lock.Lock(-1);
    reinterpret_cast<std::vector<unsigned int> *>(&console->messages)->push_back((unsigned int &)s);
    reinterpret_cast<std::vector<unsigned int> *>(&console->messagePositions)->push_back((unsigned int &)seconds);
    lock.Unlock();
    return saved->GetId();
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

extern const unsigned short DAT_00AF02C0;

// From src/App/0x00844420_Console_Console_OnCharacter.cpp
// FUNCTION: 0x00844420
void *Console::Console::OnCharacter(unsigned short ch)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    if (isOpen == 0)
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
    if (reinterpret_cast<CCModule *>(g_clientExoApp->GetModule()->AsModule()) == 0)
        return L"FAILURE";
    if (&reinterpret_cast<CCModule *>(g_clientExoApp->GetModule()->AsModule())->variableTable == 0)
        return L"FAILURE";
    {
        ECBase::ECString cmd(commandLine);
        ECBase::ECString script;
        unsigned firstSeparator = cmd.find_first_of(L" \t\n", 0);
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
        unsigned pos = cmd.find_first_of(L" \t\n", firstSeparator);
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
        if (pos < cmd.size() && (argumentStart = cmd.find_first_not_of(L" \t\n", pos)) != ECBase::ECString::npos)
        {
            args = cmd.CheckedSubstring(argumentStart, cmd.size() - argumentStart);
        }
        else
        {
            args.Assign(L"");
        }
        unsigned objectId = g_clientExoApp->player->controlledId;
        CCModule *module = reinterpret_cast<CCModule *>(g_clientExoApp->GetModule()->AsModule());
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

float Console::Console::s_lineDuration = 10.0f;

ECBase::ECString Console::Console::s_result;

// Startup-constructed arrays preceding RefreshModuleResources/AddRecipe (0x00C33A9C, 0x00C33AAC;
// inits 0x00AD05C0, 0x00AD05E0, atexit 0x00AD6880, 0x00AD6890).
#pragma bss_seg(push, ".bss$c0")
static ECBase::ECDynArray<void *> s_consoleCommandNodes(0);
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$c1")
static ECBase::ECDynArray<ECBase::ECString> s_consoleCommandNames(0);
#pragma bss_seg(pop)

// Startup-constructed console mutex (0x00C39CD4; init 0x00AD3930, atexit 0x00AD8AE0).
#pragma bss_seg(push, ".bss$cm")
static Multithreading::Mutex s_consoleMutex(1, 0);
#pragma bss_seg(pop)

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).
#include "ECBase/ECDynArrayOps.h"

// folded in the exe with Stub::SetFloat_0x20 (0x00A55D60); out of line here: the constructor
// 0x008449B0 calls it
void Console::ConsoleString::SetTimeToLive(float seconds)
{
    remainingSeconds = seconds;
}

// folded in the exe with WStringMap<void *>::WStringMap (0x004F6EB0) and Insert (0x004601F0)
template <> __declspec(noinline) WStringMap<Console::ConsoleFunc *>::WStringMap(Console::ConsoleFunc *defaultValue)
{
    this->defaultValue = defaultValue;
}

template <>
__declspec(noinline) bool WStringMap<Console::ConsoleFunc *>::Insert(const ECBase::ECString &key,
                                                                     Console::ConsoleFunc *const &value)
{
    return map.insert(Map::value_type(key, value)).second;
}
