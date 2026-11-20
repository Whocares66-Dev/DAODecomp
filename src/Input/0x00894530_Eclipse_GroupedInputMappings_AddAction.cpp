namespace std {
struct wstring {
    int pad[7];
};
template <class T>
class vector {
public:
    void push_back(const T& value);
    T& back();
    int pad[4];
};
}

unsigned int Crc32Wide(void* data, int length);

namespace Eclipse {
class GroupedInputMappings {
public:
    class AttrStub {
    public:
        virtual void vf00();
        virtual void vf04();
        virtual bool vf08(unsigned int id);
        virtual void vf0c(unsigned int crc, void* p);
        virtual void vf10();
        virtual void vf14(std::wstring* key, unsigned int crc);
        virtual unsigned int vf18(std::wstring* key);
    };
    class GroupedInputs {
    public:
        GroupedInputs(std::wstring* name, int a, int b, int c);
        char pad0[0x1c];
        int sub;
        char pad1[0x11c];
    };

    void AddAction(void* key, int a, int b, int c);

    char pad0[0x58];
    AttrStub attr;
    char pad1[0x7c];
    std::vector<GroupedInputs*> actions;
};

// FUNCTION: 0x00894530
void GroupedInputMappings::AddAction(void* key, int a, int b, int c)
{
    if (!attr.vf08(attr.vf18((std::wstring*)key))) {
        std::wstring* k = (std::wstring*)key;
        key = new GroupedInputs(k, a, b, c);
        actions.push_back((GroupedInputs*)key);
        GroupedInputs* last = actions.back();
        int* sp = last ? &last->sub : 0;
        int* ws = (int*)k;
        int len = ws[5];
        void* data;
        if ((unsigned int)ws[6] >= 8u)
            data = (void*)ws[1];
        else
            data = ws + 1;
        unsigned int crc = Crc32Wide(data, len);
        attr.vf0c(crc, sp);
        attr.vf14(k, crc);
    }
}
}
