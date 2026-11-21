namespace Core {
template<class T> struct ListQueue { ListQueue(unsigned int); ListQueue(const ListQueue&); int pad[4]; };
}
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
    map(Core::ListQueue<V> l);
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
    void* receiver;
    std::vector<Entry> texts;
    std::map<KeyWord, std::list<Entry*> > byKeyWithModifiers;
    std::map<KeyWord, std::list<Entry*> > byKeyWithoutModifiers;
    unsigned char remapping;
};

// FUNCTION: 0x0087D280
InputMapper::InputMapper()
    : receiver(0),
      texts(0),
      byKeyWithModifiers(Core::ListQueue<std::list<Entry*> >(0)),
      byKeyWithoutModifiers(Core::ListQueue<std::list<Entry*> >(0)),
      remapping(0)
{
    BuildKeyNames();
}

