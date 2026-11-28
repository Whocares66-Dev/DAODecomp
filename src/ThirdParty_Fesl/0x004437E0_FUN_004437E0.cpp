namespace Physics
{
struct MemoryReadStream
{
    MemoryReadStream *vfunction8(const char *);
};
} // namespace Physics
struct Key
{
};
struct Node
{
    Node *left;
    Node *right;
    Node *parent;
    int color;
};
struct FeslTree
{
    int unk0;
    Node head;
    int count;
    Physics::MemoryReadStream stream;
    FeslTree(const FeslTree &);
    Node **FUN_00442250(Node **, Key *);
};
struct FeslContext
{
    int pad[6];
    void FUN_004422B0(void *);
};
struct Owner
{
    int pad[6];
    void FUN_00442330(Node *);
};
struct Layout
{
    int unk0;
    Node head;
    int count;
    Physics::MemoryReadStream stream;
    void FUN_004422F0(Physics::MemoryReadStream *);
};
Layout *__fastcall FUN_004422F0(Layout *, void *, Physics::MemoryReadStream *);
struct Entry
{
    virtual void vf0();
    virtual char *vf4();
    Entry *next;
};
struct FeslObject
{
    char pad[24];
    Entry *entries;
    bool FUN_004437E0(Key *, char *);
};
// Searches matching entries for the supplied key.
// FUNCTION: 0x004437E0
bool FeslObject::FUN_004437E0(Key *key, char *target)
{
    if (target && key)
    {
        Physics::MemoryReadStream stream;
        Layout layout;
        layout.FUN_004422F0(stream.vfunction8("EASTL set"));
        Entry *entry = entries;
        while (entry)
        {
            char *value = 0;
            if (entry)
            {
                value = entry->vf4();
                entry = entry->next;
            }
            if (target == value)
            {
                FeslTree tree(*(FeslTree *)(value + 0xe0));

                tree.FUN_00442250((Node **)&stream, key);
                if (*(Node **)&stream != &tree.head)
                {
                    ((Owner *)&tree)->FUN_00442330(tree.head.parent);
                    ((FeslContext *)&layout)->FUN_004422B0(layout.head.parent);
                    return true;
                }
                ((Owner *)&tree)->FUN_00442330(tree.head.parent);
            }
        }
        ((FeslContext *)&layout)->FUN_004422B0(layout.head.parent);
    }
    return false;
}
