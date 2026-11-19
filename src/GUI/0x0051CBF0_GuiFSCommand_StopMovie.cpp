namespace std {
class wstring {
public:
    wstring(const char* text);
    ~wstring();
    void operator=(const wstring& other);
    wchar_t buf[8];
    unsigned unk10;
    unsigned size;
    unsigned capacity;
};
}

namespace Messages {
void Post(void* message, void* receiver);
}

class StopMovieMessage {
public:
    StopMovieMessage(const std::wstring& source);
    int pad[8];
};

extern int g_scaleformManager;

class GuiFSCommand {
public:
    static void StopMovie(const std::wstring& fallback, const char* name);
};

// FUNCTION: 0x0051CBF0
void GuiFSCommand::StopMovie(const std::wstring& fallback, const char* name)
{
    std::wstring local(name);
    if (local.size == 0) {
        local = fallback;
    }
    void* message = new StopMovieMessage(local);
    Messages::Post(message, (void*)g_scaleformManager);
}
