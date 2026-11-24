#include <string>
template<> std::basic_string<wchar_t>::basic_string();
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();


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
