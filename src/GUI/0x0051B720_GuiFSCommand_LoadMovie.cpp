namespace std {
class wstring {
public:
    wstring(const char* text);
    ~wstring();
private:
    wchar_t* ptr;
    unsigned size;
    unsigned capacity;
    unsigned buf0, buf1, buf2, buf3;
};
}

namespace GUI {
class ScaleformManager {
public:
    void PreloadMovieDef(void* name);
};
}

extern GUI::ScaleformManager* g_scaleformManager;

class GuiFSCommand {
public:
    static void LoadMovie(int unused, const char* name);
};

// FUNCTION: 0x0051B720
void GuiFSCommand::LoadMovie(int unused, const char* name)
{
    std::wstring local(name);
    g_scaleformManager->PreloadMovieDef(&local);
}
