/* Madden 64 type-1 LZ core: single-root Okumura-style binary tree (see tools/madden_lzta.py). */
#define ROOT (N + 1)
/* Okumura binary-tree greedy parser for Madden type-1 LZ (lane L14).
 * Mirrors tools/madden_lzta.py TreeMatchFinder exactly. */
#include <stdlib.h>
#include <string.h>
#define N 65536
#define F 127
#define NIL N
typedef struct { int left[N+257], right[N+257], parent[N+257]; long absol[N]; } T;

static void tdelete(T *t, long a) {
    int node = (int)(a % N), r;
    if (t->absol[node] != a || t->parent[node] == NIL) return;
    if (t->right[node] == NIL) r = t->left[node];
    else if (t->left[node] == NIL) r = t->right[node];
    else {
        r = t->left[node];
        if (t->right[r] != NIL) {
            while (t->right[r] != NIL) r = t->right[r];
            t->right[t->parent[r]] = t->left[r];
            if (t->left[r] != NIL) t->parent[t->left[r]] = t->parent[r];
            t->left[r] = t->left[node];
            t->parent[t->left[node]] = r;
        }
        t->right[r] = t->right[node];
        t->parent[t->right[node]] = r;
    }
    if (r != NIL) t->parent[r] = t->parent[node];
    if (t->right[t->parent[node]] == node) t->right[t->parent[node]] = r;
    else t->left[t->parent[node]] = r;
    t->parent[node] = NIL;
}

static int tinsert(T *t, const unsigned char *d, long n, long a, long *bestpos) {
    int node = (int)(a % N), best = 0, cmp = 1, cand = ROOT;
    long lim = n - a < F ? n - a : F;
    t->absol[node] = a; t->left[node] = t->right[node] = NIL; *bestpos = -1;
    for (;;) {
        if (cmp >= 0) {
            if (t->right[cand] != NIL) cand = t->right[cand];
            else { t->right[cand] = node; t->parent[node] = cand; return best; }
        } else {
            if (t->left[cand] != NIL) cand = t->left[cand];
            else { t->left[cand] = node; t->parent[node] = cand; return best; }
        }
        long src = t->absol[cand]; int len = 0;
        while (len < lim && d[a+len] == d[src+len]) len++;
        if (len > best) { best = len; *bestpos = src; }
        if (len >= lim) {
            t->parent[node] = t->parent[cand]; t->left[node] = t->left[cand]; t->right[node] = t->right[cand];
            if (t->left[cand] != NIL) t->parent[t->left[cand]] = node;
            if (t->right[cand] != NIL) t->parent[t->right[cand]] = node;
            if (t->right[t->parent[cand]] == cand) t->right[t->parent[cand]] = node;
            else t->left[t->parent[cand]] = node;
            t->parent[cand] = NIL;
            return best;
        }
        cmp = (int)d[a+len] - (int)d[src+len];
    }
}

static T *tnew(void) {
    T *t = malloc(sizeof(T)); int i;
    if (!t) return 0;
    for (i = 0; i < N+257; i++) t->left[i] = t->right[i] = t->parent[i] = NIL;
    for (i = 0; i < N; i++) t->absol[i] = -1;
    return t;
}

/* Greedy parse. Writes copy tokens (pos,len,dist); returns count or -1. */
long lzta_parse(const unsigned char *d, long n, long *pos, int *len, int *dist) {
    T *t = tnew(); long p = 0, k = 0, bp;
    if (!t) return -1;
    while (p < n) {
        if (p >= N) tdelete(t, p - N);
        int L = tinsert(t, d, n, p, &bp);
        if (L > F) L = F;
        if (L >= 3) {
            pos[k] = p; len[k] = L; dist[k] = (int)(p - bp); k++;
            for (int o = 1; o < L; o++) { long q = p + o; if (q >= N) tdelete(t, q - N); tinsert(t, d, n, q, &bp); }
            p += L;
        } else p++;
    }
    free(t);
    return k;
}
