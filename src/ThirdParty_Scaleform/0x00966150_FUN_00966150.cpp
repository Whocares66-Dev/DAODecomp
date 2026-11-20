// Forwards two constructor arguments into the InitVisitor fields.
class InitVisitor {
public:
    virtual ~InitVisitor();
    int field_4;
    int field_8;
    InitVisitor(int first, int second);
};

// FUNCTION: 0x00966150
InitVisitor::InitVisitor(int first, int second)
{
    field_4 = first;
    field_8 = second;
}
