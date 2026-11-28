class FeslContext
{
  public:
    void FUN_0042E390(int);
};
class ContextProvider
{
  public:
    virtual FeslContext *Get();
};
class Manager
{
  public:
    virtual void f00();
    virtual void f04();
    virtual void f08();
    virtual void f0c();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1c();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual void f2c();
    virtual void f30();
    virtual void f34();
    virtual void f38();
    virtual void f3c();
    virtual void f40();
    virtual void f44();
    virtual void f48();
    virtual void f4c();
    virtual void f50();
    virtual void f54();
    virtual void f58();
    virtual void f5c();
    virtual ContextProvider *Get();
};
extern Manager *DAT_00C1D9E4;
extern int DAT_00AE56C0, DAT_00AE5674, DAT_00AE1A0C, DAT_00AE55A0;
namespace Fesl
{
class FeslDate
{
  public:
    virtual ~FeslDate()
    {
    }
};
} // namespace Fesl
void __stdcall FUN_0041CEC0(void *, int);
struct Node
{
    void FUN_0041CEC0(void *, int);
    Node *next;
    int unk4;
    int *vtable;
    char pad[0x78];
    int *innerVtable;
    Node *innerNext;
    int unk8c;
};
// Destroys the nodes in a Fesl list and their nested date nodes.
// FUNCTION: 0x0043A900
void __fastcall FUN_0043A900(Node *head)
{
    Node *cursor = head->next;
    if (cursor == head)
        return;
    Node *end;
    do
    {
        Node *node = cursor;
        cursor = node->next;
        int **obj = &node->vtable;
        node->vtable = &DAT_00AE56C0;
        ContextProvider *first = DAT_00C1D9E4->Get();
        if (first && first->Get())
        {
            ContextProvider *p = DAT_00C1D9E4->Get();
            FeslContext *context = p ? p->Get() : 0;
            context->FUN_0042E390((int)obj);
        }
        *(int **)((char *)obj + 0x7c) = &DAT_00AE5674;
        Node *innerHead = (Node *)((char *)obj + 0x80);
        Node *inner = innerHead->next;
        if (inner != innerHead)
        {
            Node *allocator = (Node *)((char *)innerHead + 8);
            do
            {
                Node *dying = inner;
                inner = inner->next;
                ((Fesl::FeslDate *)((char *)dying + 0x18))->Fesl::FeslDate::~FeslDate();
                allocator->FUN_0041CEC0(dying, 0x68);
            } while (inner != innerHead);
        }
        end = *(Node *volatile *)&head;
        *(int *volatile *)((char *)obj + 0x7c) = &DAT_00AE1A0C;
        *(int *volatile *)obj = &DAT_00AE55A0;
        ((Node *)((char *)end + 8))->FUN_0041CEC0(node, 0x98);
    } while (cursor != end);
}
