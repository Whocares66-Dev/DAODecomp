struct HashData { unsigned length; unsigned pad[2]; unsigned char text[1]; };
struct HashInput { HashData* data; };
struct Progress { unsigned loaded, total; };
struct Pair {
    const HashInput* input;
    const Progress* value;
    __forceinline Pair(const HashInput& key, const Progress& progress)
        : input(&key), value(&progress) {}
};
struct FUN_009BBC70_Class {
    void FUN_009BBA90(const Pair& input, unsigned hash);
    void FUN_009BBC70(const HashInput& key, const Progress& progress);
};
unsigned __stdcall FUN_0090F100(const unsigned char*, unsigned, unsigned);
struct HashArgs { unsigned length; const unsigned char* text; };
__forceinline unsigned HashText(HashArgs args) { return FUN_0090F100(args.text, args.length, 0x1505); }
// Computes a case-insensitive hash and inserts a string/progress pair.
// FUNCTION: 0x009BBC70
void FUN_009BBC70_Class::FUN_009BBC70(const HashInput& key, const Progress& progress) {
    Pair pair(key, progress);
    HashData* data = key.data;
    unsigned length = data->length & 0x7fffffff;
    const unsigned char* text = data->text;
    HashArgs args = { length, text };
    unsigned hash = HashText(args);
    FUN_009BBA90(pair, hash);
}
