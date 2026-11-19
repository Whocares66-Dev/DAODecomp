namespace Gff4 {
class StructReader {
public:
    void * GetListPtrById(void* out, unsigned int id);
    int pad[4];
};
class ImageView {
public:
    void GetRootStructReader(StructReader* out);
};
}

class Conversation {
public:
    char pad0[0x20];
    int GetLineCount();
};

// FUNCTION: 0x007F0010
int Conversation::GetLineCount()
{
    Gff4::StructReader root;
    int tmp[3];
    reinterpret_cast<Gff4::ImageView*>(reinterpret_cast<char*>(this) + 0x20)->GetRootStructReader(&root);
    int* p = (int*)root.GetListPtrById(tmp, 0x2ee2);
    if (*p != 0) {
        return *(int*)*p;
    }
    return 0;
}
