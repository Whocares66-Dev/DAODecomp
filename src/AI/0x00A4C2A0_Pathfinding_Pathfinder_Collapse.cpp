#include "Pathfinding/Pathfinder.h"

// FUNCTION: 0x00A4C2A0
int Pathfinding::Pathfinder::Collapse(Path* path, int first, int last)
{
    Pathfinding::Path* p = path;
    int n = last - first;
    if (n < 2) {
        return 0;
    }
    __declspec(align(16)) Vector3 local_30;
    __declspec(align(16)) Vector3 local_20;
    local_30.CopyXYZ(p->GetWaypoint(last));
    local_20.CopyXYZ(p->GetWaypoint(first));
    bool canWalk = this->CanWalkStraight(&local_20.x, &local_30.x, 0, 0);
    if (canWalk) {
        if (n - 1 > 0) {
            int k = n - 1;
            do {
                p->RemoveWaypoint(first + 1);
                k = k - 1;
            } while (k != 0);
        }
        float twice = this->smoothingSize + this->smoothingSize;
        if (IsFartherThan2D((float*)p->GetWaypoint(first), (float*)p->GetWaypoint(first + 1), twice) != 0) {
            int cnt = (int)(Distance2D((float*)p->GetWaypoint(first), (float*)p->GetWaypoint(first + 1)) / this->smoothingSize);
            float* w1 = (float*)p->GetWaypoint(first + 1);
            float* w0 = (float*)p->GetWaypoint(first);
            if (cnt > 0) {
                float denom = (float)(cnt + 1);
                int i = 1;
                int c = cnt;
                do {
                    local_30.x = w1[0] - ((float)i * (w1[0] - w0[0])) / denom;
                    local_30.y = w1[1] - ((w1[1] - w0[1]) * (float)i) / denom;
                    local_30.z = w1[2] - ((w1[2] - w0[2]) * (float)i) / denom;
                    p->InsertWaypoint(&local_30.x, first + 1);
                    i = i + 1;
                    c = c - 1;
                } while (c != 0);
            }
            last = last - cnt;
        }
        return (last - first) - 1;
    } else {
        int mid = last - n / 2;
        int r1 = this->Collapse(path, first, mid);
        int r2 = this->Collapse(path, mid - r1, last - r1);
        return r2 + r1;
    }
}
