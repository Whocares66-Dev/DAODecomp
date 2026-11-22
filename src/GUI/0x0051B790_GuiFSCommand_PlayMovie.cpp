#include <new>
#include "PlayMovieMessage.h"

extern void* g_scaleformManager;

namespace Messages {
void Post(void* message, void* receiver);
}

class GuiFSCommand {
public:
    static void PlayMovie(int unused, const wchar_t* name);
};

// FUNCTION: 0x0051B790
void GuiFSCommand::PlayMovie(int unused, const wchar_t* name)
{
    Messages::Post(new PlayMovieMessage(name), g_scaleformManager);
}
