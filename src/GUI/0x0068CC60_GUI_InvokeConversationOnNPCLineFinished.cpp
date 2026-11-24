#include "ECBase/ECString.h"
// Candidate for 0x0068CC60 GUI::InvokeConversationOnNPCLineFinished.



namespace GUI {
class ScaleformManager {
public:
    int FindMovie(const ECBase::ECString& name);
};
}

class GuiMovie {
public:
    void Invoke(const char* method, void* a, void* b, int c);
};

extern int __security_cookie;
extern GUI::ScaleformManager* g_scaleformManager;

// FUNCTION: 0x0068CC60
namespace GUI {
void __cdecl InvokeConversationOnNPCLineFinished()
{
    int args[4];
    int movie;
    {
        movie = g_scaleformManager->FindMovie("conversation");
    }
    if (movie != 0) {
        args[0] = 0;
        ((GuiMovie*)movie)->Invoke("Conversation.OnNPCLineFinished", args, 0, 0);
    }
}
}
