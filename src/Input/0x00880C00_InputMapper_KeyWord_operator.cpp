namespace InputMapper {
struct KeyWord {
    unsigned int word;
    unsigned int state;
    KeyWord(const unsigned int *first, const unsigned int *second);
    int operator==(const unsigned int *other) const;
};
}

// FUNCTION: 0x00880C00
int InputMapper::KeyWord::operator==(const unsigned int *other) const
{
    if (word == other[0] && state == other[1]) {
        return 1;
    }
    return 0;
}
