struct ECMemory {
    static void operator_delete(void* p);
};

struct Node { Node* left; };
class GuiMovieSet;
struct Iter { GuiMovieSet* c; Node* n; Iter(GuiMovieSet* a, Node* b) : c(a), n(b) {} };

class GuiMovieSet {
public:
    void FUN_00529440(void* out, Iter a, Iter b);
    ~GuiMovieSet();
    int unk0;
    Node* head;
    int unk8;
};

// FUNCTION: 0x0052A7B0
GuiMovieSet::~GuiMovieSet()
{
    int local[2];
    FUN_00529440(local, Iter(this, head->left), Iter(this, head));
    ECMemory::operator_delete(head);
    head = 0;
    unk8 = 0;
}
