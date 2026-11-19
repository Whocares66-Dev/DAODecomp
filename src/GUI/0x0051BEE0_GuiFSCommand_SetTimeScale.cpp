namespace std {
class wstring {
public:
    wstring(const char* text);
    ~wstring();
private:
    wchar_t* ptr;
    unsigned size;
    unsigned capacity;
    wchar_t buf[8];
};
}

class ScriptBackend {
public:
    float ForScript_StringToFloat();
};

class GuiMovie {
public:
    void SetTimeScale(float scale);
};

class GuiFSCommand {
public:
    static void SetTimeScale(GuiMovie* movie, const char* text);
};

// FUNCTION: 0x0051BEE0
void GuiFSCommand::SetTimeScale(GuiMovie* movie, const char* text)
{
    std::wstring str(text);
    ScriptBackend* sb = reinterpret_cast<ScriptBackend*>(&str);
    movie->SetTimeScale(sb->ForScript_StringToFloat());
}
