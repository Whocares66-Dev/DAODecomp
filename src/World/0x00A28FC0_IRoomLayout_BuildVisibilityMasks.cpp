#include <string.h>
#include "IAreaLayout.h"

// FUNCTION: 0x00A28FC0
void IRoomLayout::BuildVisibilityMasks(IAreaLayout* layout)
{
    if (layout != 0) {
        unsigned int count = visibilityList.InlineSize();
        unsigned int* ids = visibilityList.Begin();
        RoomMask* rb = &masks;
        rb->SetOwn(GetIndex());
        unsigned int i = 0;
        if (count > 0) {
            do {
                IRoomLayout* room = static_cast<IRoomLayout*>(layout->GetRoomById(ids[i]));
                if (room != 0) {
                    Bits4 bits = rb->FromIndex(room->GetIndex());
                    Bits4* vb = &rb->own;
                    vb->a = vb->a | bits.a;
                    vb->b = vb->b | bits.b;
                    vb->c = vb->c | bits.c;
                    vb->d = vb->d | bits.d;
                }
                i = i + 1;
            } while (i < count);
        }
    }
    else {
        memset(&masks.vis, -1, 16);
        memset(&masks.own, -1, 16);
    }
}