extern char DAT_00c11c34;
extern "C" void __cdecl _invalid_parameter_noinfo(void);

class Conversation {
public:
    struct Participant {
        int pad[5];
    };
    int unk0;
    Participant* first;
    Participant* last;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline Participant& ElementAt(unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    void* VectorAtOrEmpty(unsigned int index);
};

// FUNCTION: 0x007EEF00
void* Conversation::VectorAtOrEmpty(unsigned int index)
{
    if (first != 0) {
        if (index < size()) {
            return &ElementAt(index);
        }
    }
    return &DAT_00c11c34;
}
