class Animation {
public:
    int* GetNeutralFloat();
};
// FUNCTION: 0x00810E90
int* Animation::GetNeutralFloat()
{
    static int s_value;
    return &s_value;
}
