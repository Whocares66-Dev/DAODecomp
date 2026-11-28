namespace std
{
class wstring
{
  public:
    int pad[7];
};

class map
{
  public:
    void *find(void *out, const void *key);
    void FUN_004E6F50(const void *key);
    void insert(const void *key, void **value);
};
} // namespace std

void __cdecl _invalid_parameter_noinfo();
extern int DAT_00C2C0E0;
class Resource
{
  public:
    static std::map s_processors;
    static void RegisterProcessor(const void *extension, void *processor);
};

struct IterTemp
{
    void *a;
    void *b;
};

// FUNCTION: 0x004E6FC0
void Resource::RegisterProcessor(const void *extension, void *processor)
{
    int sentinel = DAT_00C2C0E0;
    IterTemp iter;
    void **node = (void **)s_processors.find(&iter, extension);
    if (*node == 0 || *node != (void *)&s_processors)
    {
        _invalid_parameter_noinfo();
    }
    if ((int)node[1] != sentinel)
    {
        s_processors.FUN_004E6F50(extension);
    }
    if (processor != 0)
    {
        s_processors.insert(extension, &processor);
    }
}
