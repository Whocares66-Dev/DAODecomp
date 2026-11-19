namespace InputMapper {
struct KeyWord {
    unsigned int word;
    unsigned int state;
    int operator<(const unsigned int *other) const;
};
}

// FUNCTION: 0x00880BE0
int InputMapper::KeyWord::operator<(const unsigned int *other) const
{
    if (word == other[0]) {
        return state < other[1];
    }
    return word < other[0];
}
