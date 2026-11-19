namespace std {
struct wstring {
    int pad[7];
};
}

class CCArea {
public:
    char* pad0[0x38c / 4];
    std::wstring eventScriptName;
    void RunEventScript(void* event, std::wstring* name);
    void RunAreaEventScript(void* event);
};

// FUNCTION: 0x0067D6D0
void CCArea::RunAreaEventScript(void* event)
{
    RunEventScript(event, &eventScriptName);
}
