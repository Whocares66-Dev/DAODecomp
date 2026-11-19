namespace std {
class wstring {
public:
    wstring();
    ~wstring();
};
}

namespace Gff4 {

struct TypeWord {
    unsigned int v;
    TypeWord(unsigned int x) { v = x; }
    TypeWord(const TypeWord& o) { v = o.v; }
};

class File {
public:
    unsigned int GetTypeSizeFwd(TypeWord typeWord);
};



class Block {
public:
    File* file;   // +0
    bool FindChild(unsigned int offset, Block** child);
    std::wstring ReadStringChecked(unsigned int offset, TypeWord typeWord);
};

__forceinline unsigned int GetSize(unsigned int v, Block** b) { return (*b)->file->GetTypeSizeFwd(TypeWord(v)); }

__forceinline std::wstring ReadElement(Block* child, int n, unsigned int size, unsigned int word) { return child->ReadStringChecked(size * n + 4, TypeWord(word)); }

class BlockRef {
public:
    Block* block;        // +0
    unsigned int unk4;   // +4
    unsigned int offset; // +8
    std::wstring GetListElementString(int index);
};

}

// FUNCTION: 0x0069BDE0
std::wstring Gff4::BlockRef::GetListElementString(int index)
{
    Gff4::Block* child = 0;
    if (block->FindChild(unk4, &child)) {
        unsigned int size = GetSize(offset, &block);
        index = index * size + 4;
        return child->ReadStringChecked(index, TypeWord(offset));
    }
    return std::wstring();
}











