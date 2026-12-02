// The original translation unit of the object 0x006169F0..0x00616F50 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "LoadGameMessage.h"
#include "ECBase/ECString.h"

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

// The int-keyed maps clear out of line (0x007F93A0).
template <> void Map<int, void *>::Tree::_Mybase::clear();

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

static __forceinline void CallPrintAt(Console::Console *self, const ECBase::ECString &text, int row, int fromBottom,
                                      float seconds)
{
    self->PrintAt(const_cast<ECBase::ECString *>(&text), row, fromBottom, seconds);
}

namespace ECResMan
{
void __cdecl ReloadChangedResources(bool flag);

}

// From src/Messaging/0x006169F0_LoadGameMessage_GetType.cpp
// FUNCTION: 0x006169F0
void *LoadGameMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00616A30_LoadGameMessage_InitType.cpp
// FUNCTION: 0x00616A30
void LoadGameMessage::InitType()
{
    if ((LoadGameMessage::GetType::s_guard & 1) == 0)
    {
        LoadGameMessage::GetType::s_guard = LoadGameMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1 && (Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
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

// From src/Messaging/0x00616B10_LoadGameMessage_Clone.cpp
// FUNCTION: 0x00616B10
void *LoadGameMessage::Clone()
{
    return new LoadGameMessage(*this);
}

// From src/Messaging/0x00616B80_LoadGameMessage_GetName.cpp
// FUNCTION: 0x00616B80
void *LoadGameMessage::GetName()
{
    static ECBase::ECString s_name(L"LoadGameMessage");
    return &s_name;
}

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

static __forceinline const wchar_t &TraceChar(const ECBase::ECString &text, unsigned int index)
{
    if (!(index <= text.size()))
    {
        _invalid_parameter_noinfo();
    }
    return text.c_str()[index];
}

extern const wchar_t DAT_00AF02B8[]; // "["

extern const wchar_t DAT_00AF02BC[]; // "]"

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

static __forceinline unsigned FindWordLength(const ECBase::ECString &text, unsigned start)
{
    return text.find_first_of(L" \t\n", start) - start;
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

extern int DAT_00AF046C;

typedef const wchar_t *(*WideCommand)(const wchar_t *);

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

extern unsigned short DAT_00AF02C0;
