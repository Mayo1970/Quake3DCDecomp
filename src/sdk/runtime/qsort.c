/* C runtime qsort (0xa7504): partition sort on 1-based indices; recurses on the smaller part and loops on the
   larger. */
typedef unsigned long size_t;

typedef struct {
    char *base;
    size_t size;
    int (*cmp)(const void *, const void *);
} Sort;

void _qsort(size_t lo, size_t hi, Sort *q);

void qsort(void *base, size_t nmemb, size_t size, int (*compar)(const void *, const void *))
{
    Sort q;

    q.base = base;
    q.size = size;
    q.cmp = compar;
    _qsort(1, nmemb, &q);
}

#define ELEM(n) (q->base + ((n) - 1) * q->size)

void _qsort(size_t lo, size_t hi, Sort *q)
{
    size_t i;
    size_t j;
    size_t k;
    size_t mid;
    const char *pv;
    int t;

    (void)&mid;
    for (;;) {
        pv = (const char *)(((mid = (hi - lo) / 2 + lo, j = hi, i = lo, mid) - 1) * q->size + (size_t)q->base);
        while (i >= 1 && i <= j) {
            for (; q->cmp(ELEM(i), pv) < 0; i++) {
            }
            while (q->cmp(pv, ELEM(j)) < 0) {
                j--;
            }
            if (i <= j) {
                for (k = 0; k < q->size; k++) {
                    t = ELEM(i)[k];
                    *(char *)((size_t)q->base + (i - 1) * q->size + k) = *(char *)((j - 1) * q->size + (size_t)q->base + k);
                    *(char *)((j - 1) * q->size + (size_t)q->base + k) = t;
                }
                if (i == mid) {
                    pv = ELEM(j);
                } else if (j == mid) {
                    pv = ELEM(i);
                }
                i++;
                j = j - 1;
            }
        }
        if (j - lo < hi - i) {
            if (lo < j) {
                _qsort(lo, j, q);
            }
            if (i < hi) {
                lo = i;
            } else {
                return;
            }
        } else {
            if (i < hi) {
                _qsort(i, hi, q);
            }
            if (lo >= j) {
                return;
            }
            hi = j;
        }
    }
}
