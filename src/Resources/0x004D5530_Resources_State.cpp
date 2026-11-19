class Resource {
public:
    int UpdateLoadState();
};

class Resources {
public:
    Resource* resource;
    int State();
};

// FUNCTION: 0x004D5530
int Resources::State()
{
    int result = 0;
    if (resource != 0)
        result = resource->UpdateLoadState();
    return result;
}
