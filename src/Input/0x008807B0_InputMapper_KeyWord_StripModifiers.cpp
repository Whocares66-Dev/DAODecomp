class InputWord {
public:
    unsigned int* StripModifiers(unsigned int* out) const;
private:
    unsigned int word;
};

namespace InputMapper {
struct KeyWord {
    unsigned int word;
    unsigned int state;
    KeyWord(const unsigned int *first, const unsigned int *second);
    void * StripModifiers(void *out);
};
}

// FUNCTION: 0x008807B0
void * InputMapper::KeyWord::StripModifiers(void *out)
{
    unsigned int tmp;
    InputMapper::KeyWord *k = (InputMapper::KeyWord *)out;
    k->InputMapper::KeyWord::KeyWord(((InputWord *)this)->StripModifiers(&tmp), &state);
    return out;
}
