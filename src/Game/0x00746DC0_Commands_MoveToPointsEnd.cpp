class Commands {
public:
    int MoveToLocationEnd(int, int);
    int MoveToPointsEnd(int a0, int a1);
};
// FUNCTION: 0x00746DC0
int Commands::MoveToPointsEnd(int a0, int a1)
{
    return MoveToLocationEnd(a0, a1);
}
