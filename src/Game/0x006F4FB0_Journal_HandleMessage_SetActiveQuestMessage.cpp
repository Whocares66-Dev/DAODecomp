namespace std {
struct wstring {
    int pad[3];
    wchar_t buf[8];
    wstring();
    wstring(const wstring& other);
    ~wstring();
};
}

struct Message {
    int unk0;
    std::wstring text;
};

class Journal {
public:
    int pad0[0x1cc / 4];
    std::wstring storyPlot;
    void SetActivePlot(void* plotResRef);
    bool HandleMessage_SetActiveQuestMessage(Message* message);
};

// FUNCTION: 0x006F4FB0
bool Journal::HandleMessage_SetActiveQuestMessage(Message* message) {
    std::wstring local(message->text);
    SetActivePlot(&local);
    return true;
}
