#pragma once
// The GUI movies' command tables: FSCommand and ExternalInterface handlers by
// the CRC32 (Crc32 0x004CA960) of their narrow names. Two engine Maps, 0x14
// bytes each (the destructor 0x00520700 empties the tree at +0x14, then the one
// at +0); a member of GUI::ScaleformManager at +0xA8. From the exe:
// - RegisterFSCommand 0x005201C0 / RegisterExternalInterface 0x00520280 (ret
// 8): the name narrowed by
//   ECString::ToNarrow 0x004C3AE0, its CRC over the wide name's length, then
//   the tree's operator[] 0x0051FD90;
// - DispatchFSCommand 0x0051F5F0 / DispatchExternalInterface 0x0051F640: the
// CRC of the narrow name, then
//   Map<unsigned int,?>::FindValue 0x0051F4F0, and the handler called when it
//   is not null.
#include "Map.h"
#include "ECBase/ECString.h"

unsigned int __cdecl Crc32(const unsigned char *data,
                           unsigned int len); // 0x004CA960

class GuiMovie;
class GFxValue;

typedef void(__cdecl *FSCommandFn)(GuiMovie *, const char *);
typedef void(__cdecl *ExternalInterfaceFn)(GuiMovie *, const GFxValue *, unsigned int);

class GuiCommands
{
  public:
    GuiCommands();                                                    // 0x00521AF0: the engine's commands
    ~GuiCommands();                                                   // 0x00520700
    static void RegisterDragonAgeCommands(GuiCommands *commandTable); // 0x00716540: the game's commands
    void DispatchFSCommand(GuiMovie *movie, const char *name, const char *arg);
    void DispatchExternalInterface(GuiMovie *movie, const char *name, const GFxValue *args, unsigned int count);
    void RegisterFSCommand(const ECBase::ECString &name, FSCommandFn handler);
    void RegisterExternalInterface(const ECBase::ECString &name, ExternalInterfaceFn handler);

    Map<unsigned int, FSCommandFn> fsCommands;                        // +0x00
    Map<unsigned int, ExternalInterfaceFn> externalInterfaceCommands; // +0x14
};
