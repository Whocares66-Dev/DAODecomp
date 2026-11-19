// Candidate for 0x0074BB30 CCPlaceable::InitFromTemplate.

#define VS(n) virtual void vs##n();

// keeps its own CCPlaceable: C2664 'CCPlaceable::LoadTemplate' : cannot convert parameter 1 from 'void *' to 'ResRef *'
class CCPlaceable {
public:
    VS(0) VS(1) VS(2) VS(3) VS(4) VS(5) VS(6) VS(7)
    VS(8) VS(9) VS(10) VS(11) VS(12) VS(13) VS(14) VS(15)
    VS(16) VS(17) VS(18) VS(19) VS(20) VS(21) VS(22) VS(23)
    VS(24) VS(25) VS(26) VS(27) VS(28) VS(29) VS(30) VS(31)
    VS(32) VS(33) VS(34) VS(35) VS(36) VS(37) VS(38) VS(39)
    VS(40) VS(41) VS(42) VS(43) VS(44) VS(45) VS(46) VS(47)
    VS(48) VS(49) VS(50) VS(51) VS(52) VS(53) VS(54) VS(55)
    VS(56) VS(57) VS(58) VS(59) VS(60) VS(61) VS(62) VS(63)
    VS(64) VS(65) VS(66) VS(67) VS(68) VS(69) VS(70) VS(71)
    VS(72) VS(73) VS(74) VS(75) VS(76) VS(77) VS(78) VS(79)
    VS(80) VS(81) VS(82) VS(83) VS(84) VS(85) VS(86) VS(87)
    VS(88) VS(89) VS(90) VS(91) VS(92) VS(93) VS(94) VS(95)
    VS(96) VS(97) VS(98) VS(99) VS(100) VS(101) VS(102) VS(103)
    VS(104) VS(105) VS(106) VS(107) VS(108) VS(109) VS(110) VS(111)
    virtual int LoadTemplate(void* a, int b, int c);
    virtual void FinishLoad(int b);
    int InitFromTemplate(void* a, int b, int c);
};

// FUNCTION: 0x0074BB30
int CCPlaceable::InitFromTemplate(void* a, int b, int c)
{
    if (LoadTemplate(a, 0, c) != 0) {
        FinishLoad(b);
        return 1;
    }
    return 0;
}
