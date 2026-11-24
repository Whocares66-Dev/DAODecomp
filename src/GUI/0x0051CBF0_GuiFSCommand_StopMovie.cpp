#include "StopMovieMessage.h"  // verified class header (tools/adopt.py)

namespace Messages {
void Post(void* message, void* receiver);
}

extern int g_scaleformManager;

class GuiFSCommand {
public:
    static void StopMovie(const ECBase::ECString& fallback, const char* name);
};

// FUNCTION: 0x0051CBF0
void GuiFSCommand::StopMovie(const ECBase::ECString& fallback, const char* name)
{
    ECBase::ECString local(name);
    if (local.size() == 0) {
        local = fallback;
    }
    void* message = new StopMovieMessage(local);
    Messages::Post(message, (void*)g_scaleformManager);
}
