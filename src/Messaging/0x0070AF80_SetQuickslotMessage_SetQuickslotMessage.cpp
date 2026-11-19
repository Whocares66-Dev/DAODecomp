// best attempt, score 4 (0 = match), Claude Haiku 5.5: Score 4: 0 bytes differ, all 101 bytes match. Only remaining issue is a reference problem: '??1SetQuickslotMessage@@QAE@XZ+0x50: one symbol, two addresses (0x0064df40 and 0x004d20a0)'. The checker resolves the Message::~Message call target to 0x004d20a0 (matched file), but the address library lists Messages::Message::~Message at 0x0064df40. NAME: 0x0070AF80 / 0x004D20A0 Messages::Message::~Message may be wrong or ambiguous with 0x0064df40 in the address library. Model: Messages::Message is a non-virtual-dtor base with a 4-byte vptr-less stand-in (int pad0[1]); a polymorphic base (virtual dtor or any virtual) makes the compiler add a vftable store at +0x28 that the original lacks, so the original's base is effectively non-polymorphic at this point, which contradicts the skeleton's vtable slots. Candidate in scratch/0x0070AF80/candidate.cpp.
// Candidate for 0x0070AF80 SetQuickslotMessage::~SetQuickslotMessage. Check: python tools/daocheck.py <this file>

namespace std {
struct wstring {
    int data[7];
    ~wstring();
};
}

namespace Messages {
class Message {
public:
    int pad0[1];
    ~Message();
};
}

class SetQuickslotMessage : public Messages::Message {
public:
    char pad0[0x10 - 0x4];
    std::wstring name10;
    std::wstring name2C;
    ~SetQuickslotMessage();
};

// FUNCTION: 0x0070AF80
SetQuickslotMessage::~SetQuickslotMessage()
{
}
