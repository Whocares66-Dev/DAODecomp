#include "../../third_party/src/zlib-1.2.3/zlib-1.2.3/deflate.h"
#include <string.h>

static int read_buf(z_streamp stream, Bytef *dest, unsigned capacity)
{
    unsigned count = stream->avail_in;
    if (count > capacity)
        count = capacity;
    if (!count)
        return 0;
    stream->avail_in -= count;
    if (stream->state->wrap == 1)
        stream->adler = adler32(stream->adler, stream->next_in, count);
    else if (stream->state->wrap == 2)
        stream->adler = crc32(stream->adler, stream->next_in, count);
    memcpy(dest, stream->next_in, count);
    stream->next_in += count;
    stream->total_in += count;
    return count;
}

// Refills the deflate window, sliding both position tables when it wraps.
// FUNCTION: 0x0083BF70
static void fill_window(deflate_state *s)
{
    unsigned width = s->w_size;
    do
    {
        unsigned available = s->window_size - s->lookahead - s->strstart;
        if (s->strstart >= width + MAX_DIST(s))
        {
            memcpy(s->window, s->window + width, width);
            s->match_start -= width;
            s->strstart -= width;
            s->block_start -= width;

            unsigned count = s->hash_size;
            Posf *pos = s->head + count;
            do
            {
                unsigned old = *--pos;
                *pos = static_cast<Pos>(old >= width ? old - width : 0);
            } while (--count);
            count = width;
            pos = s->prev + count;
            do
            {
                unsigned old = *--pos;
                *pos = static_cast<Pos>(old >= width ? old - width : 0);
            } while (--count);
            available += width;
        }
        if (!s->strm->avail_in)
            return;

        s->lookahead += read_buf(s->strm, s->window + s->strstart + s->lookahead, available);
        if (s->lookahead >= MIN_MATCH)
        {
            s->ins_h = s->window[s->strstart];
            s->ins_h = ((s->ins_h << s->hash_shift) ^ s->window[s->strstart + 1]) & s->hash_mask;
        }
    } while (s->lookahead < MIN_LOOKAHEAD && s->strm->avail_in);
}

void flush_pending(z_streamp stream);
static __forceinline void flush_stored(deflate_state *s, int final)
{
    charf *start = s->block_start >= 0 ? reinterpret_cast<charf *>(s->window + s->block_start) : 0;
    _tr_flush_block(s, start, s->strstart - s->block_start, final);
    s->block_start = s->strstart;
    flush_pending(s->strm);
}

int deflate_stored(deflate_state *s, int flush)
{
    ulg limit = s->pending_buf_size - 5;
    if (limit > 0xffff)
        limit = 0xffff;
    for (;;)
    {
        if (s->lookahead <= 1)
        {
            fill_window(s);
            if (!s->lookahead && flush == Z_NO_FLUSH)
                return 0;
            if (!s->lookahead)
                break;
        }
        s->strstart += s->lookahead;
        s->lookahead = 0;
        unsigned end = s->block_start + limit;
        if (!s->strstart || s->strstart >= end)
        {
            s->lookahead = s->strstart - end;
            s->strstart = end;
            flush_stored(s, 0);
            if (!s->strm->avail_out)
                return 0;
        }
        if (s->strstart - s->block_start >= MAX_DIST(s))
        {
            flush_stored(s, 0);
            if (!s->strm->avail_out)
                return 0;
        }
    }
    flush_stored(s, flush == Z_FINISH);
    if (!s->strm->avail_out)
        return flush == Z_FINISH ? 2 : 0;
    return flush == Z_FINISH ? 3 : 1;
}