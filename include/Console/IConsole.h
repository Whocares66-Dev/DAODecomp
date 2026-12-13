#pragma once
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"

class WideStringStream;
namespace ECBase
{
class ECString;
}

namespace Console
{
class IConsole
{
  public:
    // Inline: ~Console 0x00844130 stores the vftable itself; the out-of-line copy 0x00840B00
    // is emitted for Console's constructor unwinding (slot 0, 0x00840B10).
    virtual ~IConsole()
    {
    }
    virtual bool BindKey(unsigned short key, const ECBase::ECString &command) = 0;
    virtual bool UnbindKey(unsigned short key) = 0;
    virtual ECBase::ECString *OnCharacter(unsigned short ch) = 0;
    virtual const ECBase::ECString &ExecuteCommand(const ECBase::ECString &line, bool quiet) = 0;
    virtual const ECBase::ECString &ExecuteStream(WideStringStream *stream, bool quiet) = 0;
    virtual void NavigateHistory(bool previous) = 0;
    virtual ECBase::ECDynArray<ECBase::ECString> *GetMatchingNames(ECBase::ECString *prefix) = 0;
    virtual int GetLineHeight() = 0;
    virtual void SetViewportHeight(int height) = 0;
    virtual void SetDisabled(bool disabled) = 0;
    virtual int AddMessage(const ECBase::ECString &text, int x, int y, float seconds) = 0;
    virtual int PrintAt(const ECBase::ECString &text, int row, int fromBottom, float seconds) = 0;
    virtual void vfunction14(int value) = 0; // slot 13: RTTI vftable of IConsole (14 slots) has
                                             // _purecall here; Console overrides it at 0x00844120
                                             // (library vfunction14: mov [ecx+0x13c],arg)
};
} // namespace Console
