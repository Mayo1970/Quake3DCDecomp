/* CRI SJ: splits a chunk after size bytes. */
#define NULL 0

typedef long Sint32;

typedef struct {
    char *data;
    Sint32 len;
} SJCK;

void SJ_SplitChunk(SJCK *whole, Sint32 size, SJCK *head, SJCK *tail)
{
    *head = *whole;
    tail->len = head->len;
    if (head->len > size) {
        head->len = size;
    }
    tail->len -= head->len;
    if (tail->len == 0) {
        tail->data = NULL;
    } else {
        tail->data = head->data + head->len;
    }
}
