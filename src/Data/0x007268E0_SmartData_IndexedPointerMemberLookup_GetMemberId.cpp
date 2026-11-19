class String
{
public:
    int WideToLongSigned();
};

namespace SmartData
{
    class IndexedPointerMemberLookup
    {
    public:
        int GetMemberId(void* name);
    };
}

// FUNCTION: 0x007268E0
int SmartData::IndexedPointerMemberLookup::GetMemberId(void* name)
{
    return ((String*)name)->WideToLongSigned();
}
