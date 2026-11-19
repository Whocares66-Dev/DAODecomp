namespace std {
template<class T> struct list {
    list(unsigned int n);
    list(const list& o);
    int pad[4];
};
template<class T> struct vector {
    vector(unsigned int n);
    ~vector();
    int pad[4];
};
template<class K, class V> struct map {
    map(V l);
    ~map();
    int pad[9];
};
}

class InputMapper {
public:
    struct Entry;
    struct KeyWord;
    InputMapper();
    static void BuildKeyNames();
    static InputMapper* Get();
    void* receiver;
    std::vector<Entry> texts;
    std::map<KeyWord, std::list<Entry*> > byKeyWithModifiers;
    std::map<KeyWord, std::list<Entry*> > byKeyWithoutModifiers;
    unsigned char remapping;
    unsigned char unk5C;
};

extern InputMapper* g_inputMapper;

// FUNCTION: 0x0087D320
InputMapper* InputMapper::Get()
{
    if (g_inputMapper == 0) {
        g_inputMapper = new InputMapper();
    }
    return g_inputMapper;
}
