namespace GUI {
class GUIPaperdoll {
public:
    float GetPortraitExpressionMax();
};
}
// FUNCTION: 0x007FDC90
float GUI::GUIPaperdoll::GetPortraitExpressionMax()
{
    static float s_expressionMax;
    return s_expressionMax;
}
