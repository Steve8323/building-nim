/* Building Nim, normal play, odd L >= 5. C11, no dependencies.
 * Running without arguments verifies the universal predecessor inclusions.
 * With remaining placements and the heights, prints First's next placement.
 * Read README.md for the induction and proof of the count cutoff. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>
#include <string.h>
#ifdef NDEBUG
#error This verifier requires assertions.
#endif

/* Counts 0..19 are exact. 20 and 21 are the two large-count parities. */
enum { N=22, CAP=235000, H=524288, CACHE=262144 };
typedef uint32_t ID;
typedef struct { ID c[N]; } Node;
static Node node[CAP];
static ID count, slots[H], memo[CAP], k1[CACHE], k2[CACHE], result[CACHE];
static ID built[8][2][8][6];
static int odd, src, dst;

/* Terminal 0..3 is a bit set. Bit t encodes the result for current
 * high XOR bit t. Nodes always have eight levels including repetitions.
 * Thus the node vector determines its level. Hash matches are checked. */
static ID make(const Node *p) {
    uint32_t h=1;
    for (int i=0; i<N; i++) h=h*65599u+p->c[i];
    h=(h^(h>>16))%H;
    while (slots[h]) {
        if (!memcmp(node[slots[h]].c,p->c,sizeof p->c)) return slots[h];
        h=(h+1)%H;
    }
    assert(count<CAP);
    node[count]=*p;
    slots[h]=count;
    return count++;
}

static ID seed(int k, int par, int x, int l) {
    /* Terminal B(0) requires odd stack count >=5 and both XOR parts zero. */
    if (k==8) return par && l>=5 && !x;
    ID *m=&built[k][par][x][l];
    if (*m) return *m;
    Node tmp;
    for (int i=0; i<N; i++)
        tmp.c[i]=seed(k+1,par^(i&1),x^((i&1)*k),l+i>=5 ? 5 : l+i);
    return *m=make(&tmp);
}

static ID constant(int k, ID z) {
    if (k==8) return z;
    ID u=constant(k+1,z);
    Node tmp;
    for (int i=0; i<N; i++) tmp.c[i]=u;
    return make(&tmp);
}

static ID predecessor(ID u, int k) {
    /* Evaluate u on the incremented board. Crossing 7 toggles the high
     * bit. An unavailable move contributes the combining identity. */
    if (k==8) return src==7 ? ((u&1)*2+(u>>1)) : u;
    if (memo[u]) return memo[u];
    Node tmp;
    for (int i=0; i<N; i++) {
        if (k==src && !i) tmp.c[i]=constant(k+1,odd ? 0 : 3);
        else {
            int j=i-(k==src)+(k==dst);
            if (j==N) j-=2;
            tmp.c[i]=predecessor(node[u].c[j],k+1);
        }
    }
    return memo[u]=make(&tmp);
}

static ID join(ID a, ID b, int k) {
    /* OR on Second's turn, AND on First's. */
    if (a==b) return a;
    if (k==8) return odd ? (a|b) : (a&b);
    uint32_t h=(a*2309u+b*123457u)%CACHE;
    if (k1[h]==a && k2[h]==b) return result[h];
    Node tmp;
    for (int i=0; i<N; i++) tmp.c[i]=join(node[a].c[i],node[b].c[i],k+1);
    k1[h]=a;
    k2[h]=b;
    return result[h]=make(&tmp);
}

/* A universal step with no moves is vacuous. Exclude the empty board
 * of zero stacks so the diagram remains restricted to the stated domain. */
static ID exclude_no_stacks(ID a) {
    if (a<4) return 0;
    Node tmp=node[a];
    tmp.c[0]=exclude_no_stacks(tmp.c[0]);
    return make(&tmp);
}

/* Retain only reachable nodes from the live roots, preserving the order
 * in which children are created before parents. All later traversals reset
 * their memo tables. The seed cache is used only at initialization. */
static void mark(ID u) {
    if (u<4 || memo[u]) return;
    memo[u]=1;
    for (int i=0; i<N; i++) mark(node[u].c[i]);
}
static void compact(ID *a, ID *b, ID *c, ID *d) {
    memset(memo,0,count*sizeof(ID));
    mark(*a); mark(*b); mark(*c); mark(*d);
    ID old=count;
    count=4;
    memset(slots,0,sizeof(slots));
    for (int i=0; i<4; i++) memo[i]=i;
    for (ID u=4; u<old; u++) if (memo[u]) {
        Node tmp;
        for (int j=0; j<N; j++) {
            assert(node[u].c[j]<u);
            tmp.c[j]=memo[node[u].c[j]];
        }
        memo[u]=make(&tmp);
        assert(memo[u]<=u);
    }
    *a=memo[*a]; *b=memo[*b]; *c=memo[*c]; *d=memo[*d];
}

/* Any child accepting at least one high XOR contributes to the minimum. */
static int lo[CAP][2];
static int mincount(ID u, int k, int all) {
    if (k==8) return u ? 0 : 999;
    if (lo[u][all]>=0) return lo[u][all];
    int best=999;
    for (int j=0; j<N; j++) {
        int q=mincount(node[u].c[j],k+1,all)+j*(all || !(k&1));
        if (q<best) best=q;
    }
    return lo[u][all]=best;
}

/* Every accepting path minimizing the number of even heights must
 * use 13 stacks of residue 0 and exactly two of residue 7. Follow
 * precisely edges realizing the computed minimum at each node.
 * Other odd residues need not be constrained for the proof. */
static void boundary(ID u, int k) {
    if (k==8) {
        assert(u);
        return;
    }
    if (memo[u]) return;
    memo[u]=1;
    int followed=0;
    for (int j=0; j<N; j++) {
        ID a=node[u].c[j];
        if (mincount(a,k+1,0)+j*!(k&1)!=lo[u][0]) continue;
        if (k==0) assert(j==13);
        if (k==7) assert(j==2);
        followed=1;
        boundary(a,k+1);
    }
    assert(followed);
}

/* Direct implication test on every tuple and both high XOR bits. */
static void subset(ID a, ID b, int k) {
    if (a==b) return;
    if (k==8) {
        assert((a&~b)==0);
        return;
    }
    uint32_t h=(a*2309u+b*123457u)%CACHE;
    if (k1[h]==a && k2[h]==b) return;
    for (int i=0; i<N; i++) subset(node[a].c[i],node[b].c[i],k+1);
    k1[h]=a;
    k2[h]=b;
}

static int accepts(ID a, const int c[8], int top) {
    for (int i=0; i<8; i++) {
        int j=c[i]<20 ? c[i] : 20+(c[i]&1);
        a=node[a].c[j];
    }
    return (a>>top)&1;
}

/* A zero target means verify all layers. Otherwise build through target. */
static ID build(int target) {
    count=4;
    ID zero=seed(0,0,0,0), cur=zero, base=zero;
    for (int r=1; r<=20; r++) {
        odd=r&1;
        ID next=constant(0,odd ? 0 : 3);
        for (src=0; src<8; src++) {
            dst=(src+1)%8;
            memset(memo,0,count*sizeof(ID));
            ID tmp=predecessor(cur,0);
            memset(k1,0,sizeof k1);
            next=join(tmp,next,0);
            if (count>50000) compact(&cur,&zero,&base,&next);
        }
        if (!odd) next=exclude_no_stacks(next);
        cur=next;
        compact(&cur,&zero,&base,&next);
        if (target) {
            if (target==r) return cur;
            continue;
        }
        printf("r=%2d live=%5u",r,count);
        if (!odd) {
            for (ID u=0; u<count; u++) lo[u][0]=lo[u][1]=-1;
            int e=mincount(cur,0,0), l=mincount(cur,0,1);
            printf(" min_even=%2d min_stacks=%2d",e,l);
            /* Check every small winning root and losing neighbors.
             * The losing proof uses the full XOR separately. */
            for (int n=5; n<N; n+=2) {
                int c[8]={n};
                assert(accepts(cur,c,0)==(r<=n+3));
            }
            if (r==14 || r==16) assert(l==11);
            if (r==18) {
                base=cur;
                assert(e==13 && l==15);
                memset(memo,0,count*sizeof(ID));
                boundary(cur,0);
                printf(" min_even_implies_c0=13_c7=2");
                memset(k1,0,sizeof k1);
                subset(cur,zero,0);
                for (int z=1; z<=13; z+=2)
                    for (int ones=0; ones<N; ones+=2) {
                        int c[8]={z,ones};
                        assert(!accepts(cur,c,0));
                    }
                printf(" B18_subset_B0=PASS boundary=PASS");
            }
            if (r==20) {
                memset(k1,0,sizeof k1);
                subset(cur,base,0);
                printf(" B20_subset_B18=PASS");
            }
        }
        puts("");
    }
    puts("PASS");
    return cur;
}

/* Input can include arbitrarily large decimal integers. Keep only the
 * last four bits and whether a value exceeds any threshold we need. */
static int decimal(const char *s, uint64_t *bounded) {
    if (!*s) return -1;
    *bounded=0;
    int low=0;
    for (; *s; s++) {
        if (*s<'0' || *s>'9') return -1;
        int d=*s-'0';
        low=(low*10+d)&15;
        if (*bounded<UINT32_MAX) *bounded=(*bounded)*10+d;
    }
    return low;
}

static int play(int argc, char **argv) {
    int n=argc-2, c[8]={0}, index[8]={0}, S=0;
    uint64_t r;
    if (n<5 || !(n&1) || decimal(argv[1],&r)<0 || r<2) return 2;
    size_t len=strlen(argv[1]);
    if ((argv[1][len-1]-'0')&1) return 2;
    for (int j=0; j<n; j++) {
        uint64_t h;
        int b=decimal(argv[j+2],&h);
        if (b<0) return 2;
        S^=b;
        if (!c[b&7]++) index[b&7]=j+1;
    }
    if (S&1) return 2;
    int pick=-1;
    uint64_t e=(uint64_t)c[0]+c[2]+c[4]+c[6];
    if (r>=20 && !S && c[7]==1) {
        /* No second residue 7 exists to match the increment mask 15. */
        pick=7;
    } else if (r>=20 && !S &&
               (r>=e+7 || (r==e+5 && (c[0]<13 || c[7]==0)))) {
        /* Consume an even, preferring residue 0. If e=r-5 we must
         * preserve c0<13 or prevent two residue-7 stacks. */
        for (int i=0; i<8; i+=2)
            if (c[i]) { pick=i; break; }
    } else {
        /* With r>=20 we need only an action outside B19. Every reply
         * then lies outside B18, preserving the long-horizon invariant. */
        int target=r>=20 ? 19 : (int)r-1;
        ID a=build(target);
        for (int i=0; i<8; i++) if (c[i]) {
            c[i]--;
            c[(i+1)%8]++;
            int bad=accepts(a,c,(S>>3)^(i==7));
            c[i]++;
            c[(i+1)%8]--;
            if (!bad) { pick=i; break; }
        }
    }
    if (pick<0) {
        puts("No move certified by this policy for the supplied board.");
        return 1;
    }
    printf("stack=%d residue_mod_8=%d\n",index[pick],pick);
    return 0;
}

int main(int argc, char **argv) {
    if (argc==1) {
        build(0);
        return 0;
    }
    int status=play(argc,argv);
    if (status==2)
        fprintf(stderr,"Usage: %s [REMAINING H1 H2 ... HL] (First to place, positive even remaining, even board sum, odd L >= 5)\n",argv[0]);
    return status;
}

