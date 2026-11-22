#include "InputModes.h"

// The game's narrow-string constructor initializes a wstring in place.
class ContextName {
    __declspec(align(4)) char storage[sizeof(std::wstring)];
    void FUN_004C4140(const char* text);

public:
    explicit ContextName(const char* text) { FUN_004C4140(text); }
    ~ContextName() { value()->~wstring(); }
    std::wstring* value() { return reinterpret_cast<std::wstring*>(storage); }
};

class GuiFSCommand {
public:
    static void ActivateContext(int unused, const char* text);
};

#pragma strict_gs_check(on)
// FUNCTION: 0x0051C000
void GuiFSCommand::ActivateContext(int unused, const char* text)
{
    ContextName name(text);
    static_cast<InputModes*>(InputModes::Get())->Push(name.value());
}
