#include <stdlib.h>
#include <new>
namespace NXU
{
char *EnumToString(int);
struct Node
{
    int unk0, unk4, unk8, unkc;
    Node *parent;
    int type;
    Node *child;
    int unk1c;
    char *text;
    int unk24;
    Node *next;
};
struct Entry
{
    int unk0, depth;
    Node *node;
    Node *unkC;
    int type;
    char *name;
    Entry *parent;
    int index;
    Entry *next;
    Entry *prev;
    __forceinline Entry(Node *n, int d, int t, Entry *p, int i)
    {
        int line = n->unk4 + 1;
        type = t;
        node = n;
        depth = d;
        unkC = n;
        name = EnumToString(t);
        parent = p;
        unk0 = line;
        index = i;
        prev = 0;
        next = 0;
    }
};
struct EntryArray
{
    Entry **begin;
    Entry **end;
    Entry **capacity;
    __forceinline int size()
    {
        return end - begin;
    }
    __forceinline unsigned cap()
    {
        if (!begin)
            return 0;
        return capacity - begin;
    }
    __forceinline void reserve(unsigned count)
    {
        if (cap() < count)
        {
            unsigned bytes = count * 4;
            Entry **p = (Entry **)malloc(bytes);
            Entry **dest = p;
            Entry **stop = end;
            for (Entry **src = begin; src != stop; ++src)
                *dest++ = *src;
            if (begin)
                free(begin);
            capacity = p + count;
            end = p + (end - begin);
            begin = p;
        }
    }
    __forceinline void push_back(Entry *const &v)
    {
        if (capacity <= end)
            reserve(size() * 2 + 2);
        *end++ = v;
    }
};
class SchemaXML
{
  public:
    Node *root;
    char pad4[8];
    bool unkC;
    char padD[3];
    Entry *first[108];
    EntryArray entries;
    bool isClass(char *, int *, Entry *, Node *);
    void preParse(Node *);
};
} // namespace NXU
// FUNCTION: 0x008B85F0
void NXU::SchemaXML::preParse(Node *nodeArg)
{
    Node *node = nodeArg;
    int depth = 0;
    Entry *last[108];
    for (int z = 0; z < 108; ++z)
        last[z] = 0;
    while (node)
    {
        if (node->type == 1)
        {
            Entry *parent = 0;
            int parentDepth = depth - 1;
            if (parentDepth >= 0)
            {
                int i = -1;
                int count = entries.size();
                i += count;
                for (; i >= 0; --i)
                {
                    Entry *current = entries.begin[i];
                    if (current->depth <= parentDepth)
                    {
                        parent = current;
                        break;
                    }
                }
            }
            int t;
            bool ok;
            {
                int type;
                char *text = node->text + 8;
                ok = isClass(text, &type, parent, node);
                t = type;
            }
            if (ok)
            {
                if (!t)
                    unkC = true;
                int index = entries.size();
                parent = new Entry(node, depth, t, parent, index);
                if (!first[t])
                    first[t] = parent;
                Entry *prev = last[t];
                if (prev)
                    prev->next = parent;
                parent->prev = prev;
                last[t] = parent;
                entries.push_back(parent);
            }
        }
        if (!node->child)
        {
            if (!node->next)
            {
                do
                {
                    if (node == root)
                        break;
                    node = node->parent;
                    --depth;
                } while (!node->next);
            }
            if (node == root)
                break;
            node = node->next;
        }
        else
        {
            ++depth;
            node = node->child;
        }
    }
}
