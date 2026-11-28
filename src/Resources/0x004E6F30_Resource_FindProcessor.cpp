// Candidate for 0x004E6F30 Resource::FindProcessor.

class WStringMap
{
  public:
    void **FUN_006003E0(void *key);
};

class Resource
{
  public:
    static WStringMap s_processors;
    static void *FindProcessor(void *extension);
};

// FUNCTION: 0x004E6F30
void *Resource::FindProcessor(void *extension)
{
    void **p = Resource::s_processors.FUN_006003E0(extension);
    return *p;
}
