extern "C" void __cdecl _invalid_parameter_noinfo(void);

namespace std {
template<class T> struct vector { static int s_default[3]; };
}

class InputBinding {
public:
    int pad[3];
    int* FirstKey(int** out);
};

namespace InputWord {
unsigned int* __cdecl Validated(unsigned int* out, const unsigned int* unused, const unsigned int* word);
}

class Input {
public:
    class Binding;
    int IsKeyValidForBinding(int* index, int* word);
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    InputBinding& operator[](unsigned int pos)
    {
        if (!(pos < size()))
            _invalid_parameter_noinfo();
        return *(first + pos);
    }
    int unk0;
    InputBinding* first;
    InputBinding* last;
};

// FUNCTION: 0x00891100
int Input::IsKeyValidForBinding(int* index, int* word)
{
    unsigned int idx = *index;
    InputBinding* b;
    if (idx < size())
        b = &(*this)[idx];
    else
        b = (InputBinding*)&std::vector<Input::Binding>::s_default;
    if (*word != 0) {
        if (*InputWord::Validated((unsigned int*)&word, (const unsigned int*)b->FirstKey(&index), (const unsigned int*)word) == 0)
            return 0;
    }
    return 1;
}
