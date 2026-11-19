struct Tmp12 {
    int a;
    int b;
    int c;
};

class GuiMovieSet {
public:
    Tmp12 FUN_00513CF0(void* record);
    void Insert(void* record);
};

// FUNCTION: 0x005145C0
void GuiMovieSet::Insert(void* record)
{
    FUN_00513CF0(record);
}
