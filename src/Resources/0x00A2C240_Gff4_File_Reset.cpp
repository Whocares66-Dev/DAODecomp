#include "Gff4/Template.h" // verified class header (tools/adopt.py)
namespace std
{
template <> class vector<Gff4::Template, allocator<Gff4::Template> >
{
  public:
    Gff4::Template *first;
    Gff4::Template *last;
    Gff4::Template *end;
    vector(const vector &);
    vector &operator=(const vector &);
    void _Tidy() throw();
    ~vector()
    {
        _Tidy();
    }
    static Gff4::Template s_default;
    int pad;
};
template <> class vector<unsigned char, allocator<unsigned char> >
{
  public:
    unsigned char *first;
    unsigned char *last;
    unsigned char *end;
    void _Tidy(bool wipe);
    int pad;
};
} // namespace std

namespace stdext
{
template <class K, class V> class hash_map
{
  public:
    void clear();
    int pad[12];
};
} // namespace stdext

namespace std
{
template <class T> class _Tree
{
  public:
    void _Erase(void *node);
};
} // namespace std

namespace Gff4
{
class FieldVec
{
  public:
    FieldVec(const FieldVec &src);
    FieldVec();
    void FUN_004DBA00(const void *src);
    int pad[4];
};

struct Pod4
{
    unsigned int v[4];
};

struct TemplateArg
{
    unsigned int id;
    unsigned int fieldCount;
    unsigned int unk8;
    unsigned int unkC;
    std::vector<Template> fields;
};

struct AlignedDef
{
    unsigned int v[4];
    std::vector<Template> fields;
};

struct TreeNode
{
    void *p0;
    void *p4;
    void *p8;
};

struct TreeHead
{
    void *pad0;
    TreeNode *head;
    unsigned int size;
};

class File
{
  public:
    AlignedDef MakeSortedStruct(TemplateArg arg);
    void *GetTemplateView(void *out, unsigned int index);
    unsigned int GetStructAlignment(void *view);
    unsigned int AppendData(unsigned int size, unsigned int alignment, const void *data, bool hasCount, int count);
    int Reset(void *templateView);
    __forceinline void Assign(const AlignedDef &sorted);

    char pad0[0x20];
    Template *templatesFirst;
    Template *templatesLast;
    Template *templatesEnd;
    std::vector<unsigned char> unk2C;
    char pad1[0x40 - 0x3c];
    stdext::hash_map<int, int> unk40;
    std::vector<unsigned char> unk70;

    std::_Tree<int> unk80;
};
} // namespace Gff4

void FUN_004DBA00(void *dst, const void *src);
void _invalid_parameter_noinfo();

void _invalid_parameter_noinfo();
__forceinline void Gff4::File::Assign(const AlignedDef &sorted)
{
    Template *pTVar4 = templatesFirst;
    unsigned int count;
    if (pTVar4 == 0 || (count = (unsigned int)(((char *)templatesLast - (char *)pTVar4) >> 5)) == 0)
        pTVar4 = &std::vector<Template>::s_default;
    else
    {
        if (!(count > 0))
            _invalid_parameter_noinfo();
        pTVar4 = templatesFirst;
    }
    *(AlignedDef *)pTVar4 = sorted;
}
// FUNCTION: 0x00A2C240
int Gff4::File::Reset(void *templateView)
{
    Pod4 viewBuf;
    Template *pTVar4;
    unsigned int count;
    {
        Assign(MakeSortedStruct(*(TemplateArg *)templateView));
    }
    unk2C._Tidy(false);
    unk70._Tidy(false);
    unk40.clear();

    TreeHead *th = (TreeHead *)&unk80;
    unk80._Erase(th->head->p4);
    th->head->p4 = th->head;
    th->size = 0;
    th->head->p0 = th->head;
    th->head->p8 = th->head;

    void *view = GetTemplateView(&viewBuf, 0);
    unsigned int align = GetStructAlignment(view);

    pTVar4 = templatesFirst;
    if (pTVar4 == 0 || (count = (unsigned int)(((char *)templatesLast - (char *)pTVar4) >> 5)) == 0)
    {
        pTVar4 = &std::vector<Template>::s_default;
    }
    else
    {
        if (!(count > 0))
        {
            _invalid_parameter_noinfo();
        }
        pTVar4 = templatesFirst;
    }
    AppendData(pTVar4->unkC, align, 0, false, 0);
    return 0;
}
