namespace std {
struct wstring {
    int pad[7];
};
}

class CCArea {
public:
    char* pad0[0x9dc / 4];
    std::wstring eventScriptName;
    void RunEventScript(void* event, std::wstring* name);
    void SetExternalInterfaceRetVal(void* event);
};

// FUNCTION: 0x0094EA90
void CCArea::SetExternalInterfaceRetVal(void* event)
{
    RunEventScript(event, &eventScriptName);
}
