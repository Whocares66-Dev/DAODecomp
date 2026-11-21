// best attempt, score 4 (0 = match), GPT-6 Luna (Codex): 0 bytes differ; sole reference problem is called member at 0x009F1100, whose address-library name is empty, so no truthful C++ member name can satisfy the checker. NAME: 0x009F1100 <empty> cannot be right because the target has no address-library name; assigning FUN_009F1100 produces a name mismatch.
struct FUN_009F13B0 {
    unsigned position;
    unsigned capacity;
    int unk8;
    unsigned** pages;

    void FUN_009F1100(unsigned index);
    void Set(unsigned* value);
};

// Forwards a value into a paged buffer, growing it when the page index reaches capacity.
// FUNCTION: 0x009F13B0
void FUN_009F13B0::Set(unsigned* value)
{
    unsigned index = position >> 6;
    if (index >= capacity) {
        FUN_009F1100(index);
    }
    pages[index][position & 0x3f] = *value;
    ++position;
}
