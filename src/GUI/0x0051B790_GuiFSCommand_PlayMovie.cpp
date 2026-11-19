#include <new>

namespace std {
class wstring {
public:
    wstring(const char* text);
    ~wstring();
private:
    int pad[7];
};
}

extern void* g_scaleformManager;

namespace Messages {
void Post(void* message, void* receiver);
}

class PlayMovieMessage {
public:
    PlayMovieMessage(const std::wstring& text);
private:
    int pad[8];
};

class GuiFSCommand {
public:
    static void PlayMovie(int unused, const char* name);
};

// FUNCTION: 0x0051B790
void GuiFSCommand::PlayMovie(int unused, const char* name)
{
    Messages::Post(new PlayMovieMessage(name), g_scaleformManager);
}
