// Candidate for 0x00695320 CCObject::PersonalSpaces.

class CCObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual float vf9C();
    static float PersonalSpaces(int* param_1, int* param_2);
};

// FUNCTION: 0x00695320
float CCObject::PersonalSpaces(int* param_1, int* param_2)
{
    float local = 0.0f;
    if (param_1 != 0) {
        local = (float)(((CCObject*)param_1)->vf9C() + 0.0);
    }
    if (param_2 != 0) {
        local = ((CCObject*)param_2)->vf9C() + local;
    }
    return local;
}
