#include "GameModeMovie.h"
// Candidate for 0x006DC130 GameModeMovie::HandleMessage_SkipMovieMessage.

#include "Stub.h"

class ClientOptions {
public:
    int pad0[0x540 / 4];
    Stub options540;
};

extern ClientOptions* g_ClientOptions;


// FUNCTION: 0x006DC130
bool GameModeMovie::HandleMessage_SkipMovieMessage(const ::SkipMovieMessage& messageRef)
{
    void* msg = (void*)&messageRef;
    if (g_ClientOptions->options540.GetByte_0xC() == 0) {
        Finish();
    }
    return true;
}
