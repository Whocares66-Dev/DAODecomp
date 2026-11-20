struct RCNode { unsigned unk0; int unk4; int refCount; char data[1]; };
struct RCPtr {
    RCNode* p;
 __forceinline const char* GetData() const { return p->data; }
    void Assign(const RCPtr& other);
    void FUN_0090F880(const RCPtr& other);
    void FUN_0090F970(const char* text);
};
bool FUN_0090C3A0(const char*);
// Combines a path prefix and a filename, inserting a separator when needed.
// FUNCTION: 0x0090C580
void FUN_0090C580(RCPtr* out, RCPtr* input)
{
    RCPtr* name = input + 1;
    if (FUN_0090C3A0(name->GetData())) {
        out->Assign(*name);
        return;
    }
    RCPtr* path = input + 2;
    unsigned length = path->p->unk0 & 0x7fffffff;
    if (length > 0) {
        out->Assign(*path);
        int last = path->GetData()[length - 1];
        if (last != '\\' && last != '/')
            out->FUN_0090F970("/");
        out->FUN_0090F880(*name);
        return;
    }
    out->Assign(*name);
}

