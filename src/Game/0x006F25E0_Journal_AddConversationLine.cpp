class Stub {
public:
    void* GetAddress_0xC();
};

class ConversationLine {
public:
    char pad0[0x88];
    ConversationLine(unsigned int speaker_name_strref, unsigned int line_strref);
};

class ConvVector {
public:
    void push_back(void* value);
};

class ConversationRecord {
public:
    char pad0[0x58];
    Stub lines;
};

void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> class ECDynArray {
public:
    static int s_default;
};
}

class Journal {
public:
    char pad0[0x188];
    Stub conversations;
    void AddConversationLine(unsigned int speaker_name_strref, unsigned int line_strref);
};

// FUNCTION: 0x006F25E0
void Journal::AddConversationLine(unsigned int speaker_name_strref, unsigned int line_strref)
{
    int* arr = (int*)conversations.GetAddress_0xC();
    if (arr[1] != 0) {
        int n = (arr[2] - arr[1]) >> 2;
        if (n != 0) {
            unsigned int cl = (unsigned int)new ConversationLine(speaker_name_strref, line_strref);
            int first = arr[1];
            line_strref = cl;
            int* piVar3;
            if (first == 0 || (n = (arr[2] - first) >> 2) == 0) {
                piVar3 = &ECBase::ECDynArray<ConversationRecord*>::s_default;
            } else {
                unsigned int idx = 0;
                if (!(idx < (unsigned int)n)) {
                    _invalid_parameter_noinfo();
                }
                piVar3 = (int*)arr[1];
            }
            ((ConvVector*)((ConversationRecord*)*piVar3)->lines.GetAddress_0xC())->push_back(&line_strref);
        }
    }
}
