#pragma once

#include <stddef.h>
#include "Console/IConsole.h"
#include "Console/ConsoleFunc.h"
#include "Console/ConsoleString.h"
#include "EC/ITimer.h"
#include "Multithreading/Mutex.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "WStringMap.h"
#include "Map.h"
#include "Input/InputNameTable.h" // Online::TextTable (0x2C bytes)
namespace Graphics { class IFont; }
namespace Renderer { class RenderContext; }

namespace Console
{
// 0x00844970: the console singleton's PrintAt (slot 12) of text in row
// `channel`, counted from the top, for `seconds`
void Print(const ECBase::ECString &text, int channel, float seconds);

// AddMessage (0x008434C0) allocates eight bytes and stores x and y in order.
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

// sizeof 0x144 (Console::Get's file, the constructor's allocation).
class Console : public IConsole
{
  public:
    virtual bool BindKey(unsigned short key, const ECBase::ECString &command); // 0x00843E70
    virtual bool UnbindKey(unsigned short key);                                // 0x00843EC0
    virtual ECBase::ECString *OnCharacter(unsigned short ch);                    // 0x00844420
    virtual const ECBase::ECString &ExecuteCommand(const ECBase::ECString &line,
                                                   bool quiet); // 0x008425C0
    virtual const ECBase::ECString &ExecuteStream(WideStringStream *stream,
                                                  bool quiet); // 0x00840DB0
    virtual void NavigateHistory(bool previous);               // 0x00841B20
    virtual ECBase::ECDynArray<ECBase::ECString> *GetMatchingNames(ECBase::ECString *prefix); // 0x00843AF0
    virtual int GetLineHeight();                               // 0x00840D40
    virtual void SetViewportHeight(int height);                // 0x00840D60
    virtual void SetDisabled(bool disabled);                   // 0x00840D70
    virtual int AddMessage(const ECBase::ECString &text, int x, int y,
                           float seconds); // 0x008434C0
    virtual int PrintAt(ECBase::ECString *text, int row, int fromBottom,
                        float seconds);    // 0x008431A0
    virtual void vfunction14(int value);   // 0x00844120
    virtual void SetFont(Graphics::IFont *font);      // 0x00840D30
    virtual void SetField_0x7C(Renderer::RenderContext * value); // 0x00840D20
    virtual void RemoveMessage(int id);    // 0x00841BF0

    Console();          // 0x00843F90
    virtual ~Console(); // 0x00844130
    bool AddFunction(ConsoleFunc *func,
                     const ECBase::ECString &name);                             // 0x00842E60
    void AutoComplete();                                                        // 0x00843B80
    void ClearInput();                                                          // 0x00840B30
    void DrawStrings();                                                         // 0x00841CC0
    void EchoInput();                                                           // 0x00840B50
    const ECBase::ECString &ExpandNestedCommands(const ECBase::ECString &text); // 0x00841660
    void ExpireStrings();                                                       // 0x008435F0
    void ExtendToCommonPrefix();                                                // 0x00841480
    void FindMatchingFunctions(ECBase::ECString *prefix);                       // 0x00843A00
    static Console *Get();                                                         // 0x008445D0
    void GetLineScreenPosition(int *outX, int *outY, int mode, int index,
                               float x);                  // 0x00840C20
    bool IsNotTraceCommand(const ECBase::ECString &text); // 0x00840FB0
    void HandleCharacter(unsigned short ch);              // 0x008442B0
    void PrintCompletions();                              // 0x008413A0
    void PrintQueuedLines();                              // 0x00841160
    const ECBase::ECString &RunCommandWithoutArguments(const ECBase::ECString &line,
                                                       bool quiet); // 0x00842460
    void SetOpen(unsigned char open);                               // 0x00843DF0
    void Update();                                                  // 0x00843930

    // The key bindings (keyBindingTable's map; the exe's operator[] 0x00842F90 is
    // std::map<unsigned short,std::wstring>'s: the key is the character).
    std::map<unsigned short, ECBase::ECString> &KeyBindings()
    {
        return reinterpret_cast<std::map<unsigned short, ECBase::ECString> &>(keyBindingTable.entries);
    }

    static float s_lineDuration;
    static ECBase::ECString s_result;

    WStringMap<ConsoleFunc *> nameMap; // +0x4
    Map<int, ConsoleString *> treeA;            // +0x30
    Map<int, ConsoleString *> treeB;            // +0x44
    ECBase::ECDynArray<ConsoleString *> messages;
    ECBase::ECDynArray<MessagePosition *> messagePositions;
    Graphics::IFont *font;
    Renderer::RenderContext *renderContext;
    Online::TextTable keyBindingTable;
    ECBase::ECDynArray<ECBase::ECString> queuedLines;
    ECBase::ECDynArray<ECBase::ECString> history;
    ECBase::ECDynArray<ECBase::ECString> matchingNames;
    ECBase::ECDynArray<ConsoleFunc *> matchingFunctions;
    unsigned char isOpen;
    unsigned char completionStarted;
    unsigned char unkEE;
    unsigned char padEF;
    int completionIndex;
    int historyIndex;
    ECBase::ECString inputLine;
    EC::ITimer *timer;
    Multithreading::Mutex mutex;
    unsigned char disabled;
    unsigned char pad139[3];
    int modeFlag;
    unsigned char printingQueuedLines;
    char pad141[3];
};
} // namespace Console

typedef char Console_size[sizeof(Console::Console) == 0x144 ? 1 : -1];
typedef char Console_nameMap[offsetof(Console::Console, nameMap) == 0x4 ? 1 : -1];
typedef char Console_keyBindingTable[offsetof(Console::Console, keyBindingTable) == 0x80 ? 1 : -1];
typedef char Console_inputLine[offsetof(Console::Console, inputLine) == 0xF8 ? 1 : -1];
typedef char Console_mutex[offsetof(Console::Console, mutex) == 0x118 ? 1 : -1];
typedef char Console_printingQueuedLines[offsetof(Console::Console, printingQueuedLines) == 0x140 ? 1 : -1];

// Free functions defined in Console.cpp, declared here once for all users.
namespace Console
{
const wchar_t * ExecuteFile(const wchar_t *);
} // namespace Console
