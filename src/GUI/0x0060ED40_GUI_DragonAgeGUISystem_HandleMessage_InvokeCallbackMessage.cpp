#pragma strict_gs_check(on)
#include <windows.h>
#include <xstring>
#include <xlocale>
namespace std { template<> const ctype<wchar_t>& use_facet<ctype<wchar_t> >(const locale&); }
#include <string>
#include <sstream>
#include <memory>
#include <vector>
// Retain an external wide-string destructor, as used by this caller.
#define throw() ; __forceinline void DestroyStorage()
#include "ECBase/ECString.h"
#undef throw
// This message header retains a 20-byte string declaration plus explicit padding.
#define wstring InvokeCallbackWideString
#include "GUI/InvokeCallbackMessage.h"
#undef wstring


extern int DAT_00ADEE0C;

namespace GUI {
class GuiMovie {
public:
    void Invoke(const char* method, void* a, void* b, int c);
};

class ScaleformManager {
public:
    GuiMovie* FindMovie(void* name);
};

class DragonAgeGUISystem {
public:
    char pad0[0x120];
    ScaleformManager* scaleformManager;
    bool HandleMessage_InvokeCallbackMessage(InvokeCallbackMessage* message);
};
}

// FUNCTION: 0x0060ED40
bool GUI::DragonAgeGUISystem::HandleMessage_InvokeCallbackMessage(InvokeCallbackMessage* message)
{
    GuiMovie* movie = scaleformManager->FindMovie(&message->name4);
    if (movie != 0) {
        struct V { int type; int p1; const wchar_t* str; int p3;
            __forceinline V() {}
            __forceinline V(const wchar_t* s) : type(5), str(s) {} };
        struct Locals { V result; std::wstring a; };
        Locals local = { V(), reinterpret_cast<ECBase::ECString&>(message->name3C).Trim(&DAT_00ADEE0C) };
        local.result.type = 0;
        V args(local.a.c_str());
        movie->Invoke(reinterpret_cast<ECBase::ECString&>(message->name20).ToUtf8().c_str(), &local.result, &args, 1);

        return true;
#pragma inline_depth(255)
    }
    return false;
}










