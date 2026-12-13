// The original translation unit of the object 0x00840B00..0x008449A0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).
#include "PCH/AppPCH.h"
#define NOMINMAX
#include "Console/Console.h"
#include "Console/TemplateConsoleFunc.h"
#include "Online/TextTable.h"
#include "CVirtualMachine.h"
#include "GraphicsStructures/Font.h"
#include "Multithreading/ScopedLock.h"
#include "WideStringStream.h"
#include "ECResMan.h"
#include <limits>

// The int-keyed line maps delete their ConsoleString* values and clear (0x007F93A0).
// The exe calls _Tree::_Erase 0x004D94A0 out of line; without this line VC8 inlines it into clear().
template __declspec(noinline) void Map<int, Console::ConsoleString *>::Tree::_Mybase::_Erase(
    Map<int, Console::ConsoleString *>::Tree::_Nodeptr);

// Update calls both empty() instantiations out of line.
template __declspec(noinline) bool std::vector<Console::ConsoleString *>::empty() const;
extern template bool std::vector<ECBase::ECString>::empty() const;

extern "C" void _ReadWriteBarrier();

#pragma intrinsic(_ReadWriteBarrier)

static inline const wchar_t &CharAtSafe(const ECBase::ECString &s, unsigned int pos)
{
    if (pos <= s.length())
        return s[pos];
    return s[s.length()];
}

extern const unsigned int DAT_00AF046C;
extern const unsigned short DAT_00AF02C0;

extern const wchar_t g_consoleLineBreak[]; // "["

extern const wchar_t g_consolePromptDelim[]; // "]"

static inline void BeginConsoleLines(Map<int, Console::ConsoleString *> &lines,
                                     Map<int, Console::ConsoleString *>::Iterator &it)
{
    if (lines.entries.size() == 0)
    {
        it.valid = false;
    }
    else
    {
        it.it = lines.entries.begin();
        it.valid = true;
    }
}

// From src/App/0x00843F90_Console_Console_Console.cpp
// FUNCTION: 0x00840B00 Console::IConsole::~IConsole

// FUNCTION: 0x00840B30
void Console::Console::ClearInput()
{
    inputLine.Assign(L"");
}

// FUNCTION: 0x00840B50
void Console::Console::EchoInput()
{
    if (isOpen != 0)
    {
        ECBase::ECString line(L">");
        line = line + inputLine;
        PrintAt(line, 0, 0, s_lineDuration);
    }
}

// FUNCTION: 0x00840C20
void Console::Console::GetLineScreenPosition(int *outX, int *outY, int mode, int index, float x)
{
    float left = x + 5.0;
    float y = 0.0f;
    switch (mode)
    {
    case 0: {
        float lineHeight = static_cast<GraphicsStructures::Font *>(font)->GetGlyphBatch()->GetLineHeight();
        y = lineHeight * index;
        break;
    }
    case 1: {
        GraphicsStructures::Font *consoleFont = static_cast<GraphicsStructures::Font *>(font);
        float height = consoleFont->GetViewportHeight();
        float lineHeight = consoleFont->GetGlyphBatch()->GetLineHeight();
        y = height - lineHeight * (index + 1);
        break;
    }
    }
    *outX = (unsigned)left;
    *outY = (unsigned)y;
}

// From src/App/0x00840D20_Console_Console_SetField_0x7C.cpp
// FUNCTION: 0x00840D20
void Console::Console::SetField_0x7C(Renderer::RenderContext *value)
{
    renderContext = value;
}

// From src/App/0x00840D30_Console_Console_SetFont.cpp
// FUNCTION: 0x00840D30
void Console::Console::SetFont(Graphics::IFont *font)
{
    this->font = font;
}

// FUNCTION: 0x00840D40
int Console::Console::GetLineHeight()
{
    if (font != 0)
    {
        return static_cast<GraphicsStructures::Font *>(font)->GetGlyphBatch()->GetLineHeight();
    }
    return 0;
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
    unsigned short lineNum = 3;
    while (!stream->AtEnd())
    {
        stream->GetLine(line);
        s_result = (line + L": ") + ExecuteCommand(line.c_str(), quiet);
        if (!quiet)
        {
            PrintAt(s_result.c_str(), lineNum, 0, s_lineDuration);
        }
        ++lineNum;
    }
    s_result.Assign(L"Executed stream");
    return s_result;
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
                ECBase::ECString command(queuedLines[i]);
                ECBase::ECString line =
                    ((ECBase::ECString(L" [") + command) + ECBase::ECString(L"] ")) + ExecuteCommand(command, true);
                row += PrintAt(line, row, 1, s_lineFadeSeconds);
            }
            ++i;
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
        unsigned int index = completionIndex % count;
        completionIndex = index;
        PrintAt(matchingFunctions[index]->GetName(), i + 2, 0, s_lineDuration);
        ++completionIndex;
        ++i;
    } while (i < n);
}

// From src/App/0x00841480_Console_Console_ExtendToCommonPrefix.cpp
// FUNCTION: 0x00841480
void Console::Console::ExtendToCommonPrefix()
{
    unsigned int pos = inputLine.length();
    unsigned int separator = inputLine.find_last_of(L" \t\n", pos);
    if (separator != ECBase::ECString::npos)
        pos -= separator + 1;
    bool more = true;
    do
    {
        wchar_t c = 0;
        unsigned int n = matchingFunctions.InlineSize();
        for (unsigned int i = 0; i < n; ++i)
        {
            const ECBase::ECString &s = matchingFunctions[i]->GetName();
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

static inline const wchar_t &ClampedCharacter(const ECBase::ECString &text, unsigned index)
{
    if (index <= text.size())
        return text.c_str()[index];
    return text.c_str()[text.size()];
}

static inline wchar_t ScanCharacter(const ECBase::ECString &text, unsigned index)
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

// FUNCTION: 0x00840FB0
bool Console::Console::IsNotTraceCommand(const ECBase::ECString &text)
{
    unsigned n = text.size();
    unsigned i = 0;
    wchar_t c = text[0];
    while (i < n)
    {
        if (c != L' ' && c != L'\t' && c != L'\n')
        {
            break;
        }
        ++i;
        if (i <= text.size())
        {
            c = text[i];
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

// From src/App/0x00841B20_Console_Console_NavigateHistory.cpp
// FUNCTION: 0x00841B20
void Console::Console::NavigateHistory(bool previous)
{
    if (history.InlineSize() != 0 && unkEE != 1 && isOpen != 0)
    {
        bool hasEntry = true;
        if (previous == true)
        {
            --historyIndex;
            if (historyIndex < 0)
                historyIndex = 0;
        }
        else
        {
            ++historyIndex;
            const int count = history.size();
            if (historyIndex >= count)
            {
                historyIndex = history.size();
                inputLine.Assign(L"");
                hasEntry = false;
            }
        }

        if (hasEntry)
        {
            inputLine = *history.At(historyIndex);
            return;
        }
    }

    // VC8 shares the guard and end-of-history return at 0x00841BDC.
    _ReadWriteBarrier();
}

// From src/App/0x00841BF0_Console_Console_RemoveMessage.cpp
// FUNCTION: 0x00841BF0
void Console::Console::RemoveMessage(int id)
{
    for (unsigned int index = 0; index < messages.InlineSize(); ++index)
    {
        if (messages[index]->GetId() != id)
            continue;
        delete messagePositions[index];
        ConsoleString *s = messages[index];
        if (s != 0)
            delete s;
        messagePositions.RemoveAt(index);
        messages.RemoveAt(index);
    }
}

// FUNCTION: 0x00841CC0
void Console::Console::DrawStrings()
{
    if (treeA.entries.size() == 0 && treeB.entries.size() == 0 && messages.empty() && isOpen == 0)
    {
        return;
    }
    font->LockVertexBuffer();
    int x;
    int y;
    {
        Map<int, ConsoleString *>::Iterator it;
        for (BeginConsoleLines(treeA, it); it.valid; treeA.Next(it))
        {
            int index = treeA.Key(it);
            ConsoleString *str = treeA.Value(it);
            if (str != 0)
            {
                GetLineScreenPosition(&x, &y, 0, index, 2.0f);
                font->DrawText(str->GetText(), x, y, str->GetColor());
            }
        }
        for (treeB.Begin(it); it.valid; treeB.Next(it))
        {
            int index = treeB.Key(it);
            ConsoleString *str = treeB.Value(it);
            if (str != 0)
            {
                GetLineScreenPosition(&x, &y, 1, index, 2.0f);
                font->DrawText(str->GetText(), x, y, str->GetColor());
            }
        }
    }
    for (unsigned int i = 0; i < messages.InlineSize(); ++i)
    {
        ConsoleString *str = messages[i];
        if (str != 0)
        {
            x = messagePositions[i]->x;
            y = messagePositions[i]->y;
            font->DrawText(str->GetText(), x, y, str->GetColor());
        }
    }
    font->Flush(renderContext);
}

// FUNCTION: 0x00841FD0 WStringMap<Console::ConsoleFunc *>::ClearAndDeleteValues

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
            s_result = *command->ExecuteNoArguments();
            if (!quiet)
            {
                PrintAt(s_result, 1, 0, s_lineDuration);
            }
        }
    }
    return s_result;
}

static inline unsigned FindWordLength(const ECBase::ECString &text, unsigned start)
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
            PrintAt(s_result.c_str(), 1, 0, s_lineDuration);
            return s_result;
        }
        s_result = *command->Execute(&args);
        if (!quiet)
        {
            PrintAt(s_result, 1, 0, s_lineDuration);
        }
    }
    return s_result;
}

static inline unsigned int ConsoleLineCount(const ECBase::ECDynArray<ECBase::ECString> &lines)
{
    const ECBase::ECString *first = lines.RawFirst();
    if (first == 0)
        return 0;
    return lines.RawLast() - first;
}

// FUNCTION: 0x00842950 std::_Tree<std::_Tmap_traits<int,Console::ConsoleString *,std::less<int>,std::allocator<std::pair<int const ,Console::ConsoleString *> >,0> >::insert

// FUNCTION: 0x00842E60
bool Console::Console::AddFunction(ConsoleFunc *func, const ECBase::ECString &name)
{
    ECBase::ECString key;
    name.ToLowerAscii(key);
    return nameMap.Insert(key, func);
}

// FUNCTION: 0x00842F90 std::map<unsigned short,ECBase::ECString>::operator[]

// FUNCTION: 0x00843090 ECBase::ECDynArray<Console::MessagePosition *>::DeleteAll

// FUNCTION: 0x008431A0
int Console::Console::PrintAt(const ECBase::ECString &text, int row, int fromBottom, float seconds)
{
    if (text.empty())
        return 0;

    ECBase::ECDynArray<ECBase::ECString> lines(0);
    unsigned int start = 0;
    unsigned int i = 0;
    for (;;)
    {
        if (ScanCharacter(text, i) == L'\n' || ScanCharacter(text, i) == 0)
        {
            static ECBase::ECString s_line;
            s_line = text.CheckedSubstring(start, i - start + 1);
            lines.push_back(s_line);
            start = i + 1;
        }
        if (ScanCharacter(text, i) == 0)
            break;
        ++i;
    }

    Map<int, ConsoleString *> *rows;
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
        ConsoleString *line = rows->entries[row];
        if (line != 0)
        {
            line->SetText(lines[k].c_str());
            line->SetTimeToLive(seconds);
        }
        else
        {
            line = new ConsoleString(lines[k].c_str(), seconds);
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

// From src/App/0x008434C0_Console_Console_AddMessage.cpp
// FUNCTION: 0x008434C0
int Console::Console::AddMessage(const ECBase::ECString &text, int x, int y, float seconds)
{
    if (text.empty())
        return -1;
    ConsoleString *s = new ConsoleString(text.c_str(), seconds);
    MessagePosition *p = new MessagePosition(x, y);
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    messages.push_back(s);
    messagePositions.push_back(p);
    lock.Unlock();
    return s->GetId();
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

    Map<int, ConsoleString *>::Iterator it;
    BeginConsoleLines(treeA, it);
    while (it.valid)
    {
        ConsoleString *s = treeA.Value(it);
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
        ConsoleString *s = treeB.Value(it);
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
            MessagePosition *position = messagePositions[i];
            messagePositions.RemoveAt(i);
            messages.RemoveAt(i);
            delete position;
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

// The unsigned-short key table constructor folds with Online::TextTable at 0x00488930.
template <> InputNames::TextTable<unsigned short>::TextTable(ECBase::ECString value)
{
    text = value;
}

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

// From src/App/0x00844120_Console_Console_vfunction14.cpp
// FUNCTION: 0x00844120
inline void Console::Console::vfunction14(int value)
{
    this->modeFlag = value;
}

// FUNCTION: 0x00844130
Console::Console::~Console()
{
    nameMap.ClearAndDeleteValues();
    treeA.DeleteValues();
    treeB.DeleteValues();
    messages.DeleteAll(false);
    messagePositions.DeleteAll(false);
    if (timer != 0)
    {
        delete timer;
        timer = 0;
    }
}

// From src/App/0x00844420_Console_Console_OnCharacter.cpp
// FUNCTION: 0x00844420
ECBase::ECString *Console::Console::OnCharacter(unsigned short ch)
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
            ECBase::ECString binding(keyBindingTable.entries[ch]);
            {
                ECBase::ECString cmd(binding.c_str());
                s_result = ExecuteCommand(cmd, false);
            }
            {
                ECBase::ECString out(s_result.c_str());
                PrintAt(out, 1, 0, s_lineDuration);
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

// FUNCTION: 0x00843AF0
ECBase::ECDynArray<ECBase::ECString> *Console::Console::GetMatchingNames(ECBase::ECString *prefix)
{
    FindMatchingFunctions(prefix);
    matchingNames.Clear(false);
    int count = matchingFunctions.size();
    for (int i = 0; i < count; ++i)
    {
        ConsoleFunc *function = *matchingFunctions.GetOrDefault(i);
        matchingNames.push_back(function->GetName());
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
            inputLine = (inputLine + (*matchingFunctions.At(0))->GetName()) + ECBase::ECString(L" ");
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
                const ECBase::ECString &name = func->GetName();
                if (name.PrefixEqualsNoCase(prefix, n) == true)
                {
                    matchingFunctions.push_back(func);
                }
            }
            nameMap.Next(iter);
        } while (iter.valid);
    }
}

// FUNCTION: 0x00843DF0
void Console::Console::SetOpen(unsigned char open)
{
    isOpen = open;
    if (open == 1)
    {
        ClearInput();
        unkEE = 0;
        historyIndex = history.size();
        return;
    }
    if (inputLine.size() > 0)
    {
        history.push_back(inputLine);
    }
}

// From src/App/0x00843E70_Console_Console_BindKey.cpp
// FUNCTION: 0x00843E70
bool Console::Console::BindKey(unsigned short key, const ECBase::ECString &command)
{
    if (command.size() == 0)
        return false;
    if (keyBindingTable.entries[key].size() != 0)
        return false;
    keyBindingTable.entries[key] = command;
    return true;
}

// From src/App/0x00843EC0_Console_Console_UnbindKey.cpp
// FUNCTION: 0x00843EC0
bool Console::Console::UnbindKey(unsigned short key)
{
    if (keyBindingTable.entries[key].size() == 0)
        return false;
    keyBindingTable.entries[key].Assign(L"");
    return true;
}

// Destroys text at +0x10, then the entries tree.
// FUNCTION: 0x00843F00
Online::TextTable::~TextTable()
{
}

// From src/App/0x008445D0_Console_Console_Get.cpp
// FUNCTION: 0x008445D0
Console::Console *Console::Console::Get()
{
    static ::Console::Console s_instance;
    return &s_instance;
}

typedef const wchar_t *(*WideCommand)(const wchar_t *);

namespace Console
{
// FUNCTION: 0x00844640
const wchar_t *ExecuteFile(const wchar_t *args)
{
    bool quiet;
    ECBase::ECString src(args);
    ECBase::ECDynArray<ECBase::ECString> parts(0);
    src.Split(L" ", &parts);
    {
        unsigned int n = parts.size();
        if (n != 0)
        {
            ECBase::ECString name(parts[0]);
            name.append(L".cns");
            quiet = false;
            if (parts.size() > 1)
            {
                ECBase::ECString arg(*parts.At(1));
                if (arg == L"-q")
                {
                    quiet = true;
                }
            }
            Resources res = Resources::Find(name, DAT_00AF046C);
            if (res.resource != 0)
            {
                ECBase::ECString text(static_cast<const char *>(res.Data()), res.Size());
                WideStringStream ss;
                ss.ResetWideStringStream(text);
                Console::Get()->ExecuteStream(&ss, quiet);
                return L"Attempted to execute file";
            }
        }
    }
    return L"Couldn't load console file.";
}

// FUNCTION: 0x00844920
bool AddTemplateFunction(const wchar_t *(*func)(const wchar_t *), const ECBase::ECString &name)
{
    Console *console = Console::Get();
    ConsoleFunc *command = TemplateConsoleFunc<WideCommand>::Create(name, func);
    bool added = console->AddFunction(command, name);
    if (!added)
        delete command;
    return added;
}

} // namespace Console
// From src/Physics/0x00844970_Console_Print.cpp
// FUNCTION: 0x00844970
void Console::Print(const ECBase::ECString &text, int channel, float seconds)
{
    Console::Get()->PrintAt(text, channel, 0, seconds);
}

const float Console::s_lineFadeSeconds = 5.0f;

float Console::Console::s_lineDuration = 10.0f;

float DAT_00c39c94 = std::numeric_limits<float>::infinity();

double DAT_00c39c70 = std::numeric_limits<double>::infinity();

// FUNCTION: 0x00AD3850 `dynamic initializer for 'DAT_00c39c94''
// FUNCTION: 0x00AD3860 `dynamic initializer for 'DAT_00c39c70''
// FUNCTION: 0x00AD3870 `dynamic initializer for 'Console::Console::s_result''
// FUNCTION: 0x00AD8A80 `dynamic atexit destructor for 'Console::Console::s_result''
ECBase::ECString Console::Console::s_result;
