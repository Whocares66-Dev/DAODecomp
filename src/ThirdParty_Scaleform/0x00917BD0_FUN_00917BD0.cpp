class FUN_009173F0_owner { public: char pad0[0x98]; unsigned char flag; void FUN_009173F0(int value); };
class GFxMovieBindProcess { public: char pad0[0x24]; FUN_009173F0_owner* task; void vfunction3(char param); };
// FUNCTION: 0x00917BD0
void GFxMovieBindProcess::vfunction3(char param) {
    FUN_009173F0_owner* p = task;
    if (p != 0) {
        if (param != 0) {
            p->flag = 1;
            return;
        }
        p->FUN_009173F0(3);
    }
}
