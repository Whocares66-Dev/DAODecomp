#pragma once

namespace Console {
class IConsole {
public:
    virtual ~IConsole();  // slot 0, 0x00840B10
    virtual bool BindKey(unsigned short key, void* command) = 0;
    virtual bool UnbindKey(unsigned short key) = 0;
    virtual void* OnCharacter(unsigned short ch) = 0;
    virtual void ExecuteCommand() = 0;
    virtual void ExecuteStream() = 0;
    virtual void NavigateHistory() = 0;
    virtual void* GetMatchingNames(void* prefix) = 0;
    virtual int GetLineHeight() = 0;
    virtual void SetViewportHeight(int height) = 0;
    virtual void SetDisabled(bool disabled) = 0;
    virtual void AddMessage() = 0;
    virtual void PrintAt() = 0;
    virtual void vfunction14(int value) = 0;  // slot 13: RTTI vftable of IConsole (14 slots) has _purecall here; Console overrides it at 0x00844120 (library vfunction14: mov [ecx+0x13c],arg)
};
}
