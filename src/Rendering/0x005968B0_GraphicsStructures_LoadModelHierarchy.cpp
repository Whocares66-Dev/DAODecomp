extern int DAT_00AF046C;
class Resources {
public:
    void* resource;
    static Resources __cdecl Find(void* id, unsigned int type);
    int Size();
    void* Data();
    ~Resources() { Release(); }
    void Release();
};
class GraphicsStructures {
public:
    class ModelHierarchyReader {
    public:
        bool ReadGff4(const void* image, unsigned int size);
    };
    bool LoadModelHierarchy(void* id);
};
// FUNCTION: 0x005968B0
bool GraphicsStructures::LoadModelHierarchy(void* id)
{
    bool result = false;
    Resources resource = Resources::Find(id, DAT_00AF046C);
    if (resource.resource != 0)
        result = ((ModelHierarchyReader*)this)->ReadGff4(resource.Data(), resource.Size());
    return result;
}
