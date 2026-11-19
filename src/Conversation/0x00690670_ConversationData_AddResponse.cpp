// Candidate for 0x00690670 ConversationData::AddResponse.

class Response {
public:
    int pad[0x90 / 4];
    Response(const void* text_ecstring, int icon);
};

class Stub {
public:
    void* GetAddress_0xC();
};

namespace std {
struct vector {
    void push_back(const void* value);
};
}

class ConversationData {
public:
    int pad0[0xA8 / 4];
    std::vector responses;   // +0xA8
    void AddResponse(const void* text_ecstring, int icon);
};

// FUNCTION: 0x00690670
void ConversationData::AddResponse(const void* text_ecstring, int icon)
{
    icon = (int)new Response(text_ecstring, icon);
    ((std::vector*)reinterpret_cast<Stub*>(&responses)->GetAddress_0xC())->push_back(&icon);
}
