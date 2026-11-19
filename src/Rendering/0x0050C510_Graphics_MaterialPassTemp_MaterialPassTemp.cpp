namespace std {
struct wstring {
    int pad[7];
    ~wstring();
};
template<class T>
struct vector {
    int pad[4];
    void _Tidy();
    ~vector();
};
template<>
struct vector<void*> {
    int pad[4];
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
};
struct _Tree {
    int unk0;
    void* head;
    int unk8;
    int unk0C;
    void* erase(void* retIter, void* firstCont, void* firstNode, void* lastCont, void* lastNode);
};
}

void operator_delete(void* p);

namespace Graphics {
class MaterialBuilderTemp {
public:
    virtual ~MaterialBuilderTemp() {}
};

class MaterialPassTemp : public MaterialBuilderTemp {
public:
    int pad4;                          // 0x04
    std::wstring unk8;                 // 0x08
    std::wstring unk24;                // 0x24
    std::wstring unk40;                // 0x40
    std::wstring unk5C;                // 0x5C
    std::wstring unk78;                // 0x78
    std::vector<void*> unk94;          // 0x94
    std::vector<void*> unkA4;          // 0xA4
    std::vector<std::wstring> unkB4;   // 0xB4
    std::vector<std::wstring> unkC4;   // 0xC4
    std::_Tree tree;                   // 0xD4
    virtual ~MaterialPassTemp();
};
}

// FUNCTION: 0x0050C510
Graphics::MaterialPassTemp::~MaterialPassTemp()
{
    std::_Tree* t = &tree;
    void* lastNode = t->head;
    void* firstNode = *(void**)lastNode;
    int retIter[2];
    t->erase(retIter, t, firstNode, t, lastNode);
    void* head = t->head;
    operator_delete(head);
    t->head = 0;
    t->unk8 = 0;
}
