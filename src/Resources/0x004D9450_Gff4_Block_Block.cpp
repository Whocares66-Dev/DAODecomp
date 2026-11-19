namespace Gff4 {
class File;
class Block {
public:
    File* file;
    unsigned int typeWord;
    void* data;
    unsigned int size;
    void* buffer;
    void* children;
    Block(File* file, unsigned int typeWord, void* data, unsigned int size, unsigned int count);
};
}

// FUNCTION: 0x004D9450
Gff4::Block::Block(File* file, unsigned int typeWord, void* data, unsigned int size, unsigned int count)
{
    this->file = file;
    this->typeWord = typeWord;
    this->data = data;
    this->size = size;
    this->buffer = (void*)count;
    this->children = 0;
}
