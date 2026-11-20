// Candidate for 0x00A68320 AnimModelLods::~AnimModelLods
#include <windows.h>

void operator_delete(void* p);

namespace std {
    class wstring {
    public:
        wstring(const wchar_t* s);
        ~wstring();
        int pad[7];
    };

    template<class T> class vector {
    public:
        void _Tidy() throw();
        ~vector();
        int pad[4];
    };

    template<> inline vector<void*>::~vector() { _Tidy(); }

    // tree iterator: {tree, node}, passed by value (two stack dwords), returned via hidden pointer
    struct _Tree_iter {
        void* tree;
        void* node;
        _Tree_iter(void* t, void* n) : tree(t), node(n) {}
    };

    class _Tree {
    public:
        int unk0;
        void* head;
        int size;
        int pad[2];
        _Tree_iter FUN_006804E0(_Tree_iter first, _Tree_iter last);
        ~_Tree() {
            _Tree_iter r = FUN_006804E0(_Tree_iter(this, *(void**)head), _Tree_iter(this, head));
            void* p = head;
            operator_delete(p);
            head = 0;
            size = 0;
        }
    };
}

class LodOwner;
class AnimModelBase;

class AnimModelLods {
public:
    LodOwner* owner;
    AnimModelBase* currentModel;
    AnimModelBase* pendingModel;
    std::_Tree mapA;
    std::_Tree mapB;
    std::vector<std::wstring> vecA[4];
    std::vector<void*> vecB[4];
    void Reset();
    ~AnimModelLods();
};

// FUNCTION: 0x00A68320
AnimModelLods::~AnimModelLods()
{
    Reset();
}

