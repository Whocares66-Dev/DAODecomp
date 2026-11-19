namespace SmartData {
class IAttribute {
public:
    int* GetTypeTag();
};
}
extern int DAT_00affd3c;
// FUNCTION: 0x005C6280
int* SmartData::IAttribute::GetTypeTag()
{
    return &DAT_00affd3c;
}
