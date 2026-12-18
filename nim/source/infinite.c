/* Independent Building Nim proof. A node is a sequence of children over all
   nonnegative multiplicities, ultimately periodic with period dividing two.
   A leaf is a bitset of achievable final XOR targets 0 and 8 under
   a zero initial high bit, on all odd stack counts at least five. No assumed count cutoff or stack bound. */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
typedef uint32_t U;
enum { BASE=65536, WORDS=2450000, H=524288, S=131072, TEMP=64 };
typedef struct { U ptr, size, a[WORDS]; } Store;
static Store space[2],*dst=&space[0],*old;
static U dict[H];
typedef struct { U a,b,out; } Entry;
static Entry cache[S];
static int col[8]={0,1,2,3,4,5,6,7};
static U action,roundNo;
static U peak, longest;
static inline U length(const Store* s,U x){return s->a[x-BASE];}
static inline U child(const Store* s,U x,U i){
    U n=length(s,x);
    if(i>=n)i=n-2+((i-n)&1u);
    return s->a[x-BASE+1+i];
}
static U intern(U *v,U n){
    assert(n>=2 && n<TEMP);
    while(n>2&&v[n-1]==v[n-3])--n;
    if(n>longest)longest=n;
    U hash=n;
    for(U i=0;i<n;i++)hash=(hash^v[i])*16777619u;
    hash=(hash^(hash>>13))&(H-1);
    while(dict[hash]){
        U id=dict[hash];
        if(length(dst,id)==n&&!memcmp(dst->a+(id-BASE)+1,v,n*sizeof(U)))return id;
        hash=(hash+1)&(H-1);
    }
    U p=dst->ptr;
    if(p+n+1>WORDS || dst->size>=H*9/10){
        fprintf(stderr,"capacity at round %u action %u, %u words and %u nodes\n",roundNo,action,p,dst->size);
        exit(2);
    }
    dst->size++;dst->a[p]=n;
    memcpy(dst->a+p+1,v,n*sizeof(U));dst->ptr+=n+1;
    if(dst->ptr>peak)peak=dst->ptr;
    return dict[hash]=BASE+p;
}
static U constant(int k,U x){
    for(int i=8;i>k;--i){U a[2]={x,x};x=intern(a,2);}
    return x;
}
static inline Entry *slot(U a,U b){
    U t=a*91815541u+b*762307u;
    return cache+((t^(t>>15))&(S-1));
}
static U copy_node(U id){
    if(id<BASE)return id;
    /* During collection only, old sequence lengths become forwarding
       pointers once the children have been copied. */
    U n=length(old,id);
    if(n>=BASE)return n;
    U v[TEMP];
    for(U j=0;j<n;j++)v[j]=copy_node(child(old,id,j));
    return old->a[id-BASE]=intern(v,n);
}
static void gc(U *a,U *b,U *c){
    old=dst;dst=old==space?space+1:space;
    dst->ptr=dst->size=0;
    memset(dict,0,sizeof dict);
    *a=copy_node(*a);*b=copy_node(*b);*c=copy_node(*c);
}
/* Combine one move preimage with the accumulated possibilities directly. */
static U fold(U x,U y,int k){
    if(x<BASE){
        assert(k==8&&y<BASE);
        if(action==7)x=((x&1)<<1)|(x>>1);
        return roundNo&1?(x|y):(x&y);
    }
    Entry *e=slot(x,y);
    if(e->a==x&&e->b==y)return e->out;
    int d=(col[k]==(int)((action+1)%8))-(col[k]==(int)action);
    U v[TEMP],n=length(dst,x)+(d<0);
    if(length(dst,y)>n)n=length(dst,y);
    assert(n<TEMP);
    for(U i=0;i<n;i++){
        U t=child(dst,y,i);
        if(!i&&d<0)v[i]=t;
        else v[i]=fold(child(dst,x,i+d),t,k+1);
    }
    *e=(Entry){x,y,intern(v,n)};
    return e->out;
}
static U clear_empty(U x,int k){
    if(k==8)return 0;
    U n=length(dst,x)+1,v[TEMP];
    assert(n<TEMP);
    for(U i=0;i<n;i++)v[i]=child(dst,x,i);
    v[0]=clear_empty(v[0],k+1);
    return intern(v,n);
}
static U known[8][8][7];
static U seed(int k,U low,U total){
    if(k==8)return !low&&(total&1)&&total>=5;

    U *ans=&known[k][low][total];if(*ans)return *ans;
    U v[7];
    for(U i=0;i<7;i++){
        U m=total+i;
        v[i]=seed(k+1,low^((i&1)*col[k]),m<5?m:6-(m&1));
    }
    return *ans=intern(v,7);
}
static U value(U x,U *c){
    for(int k=0;k<8;++k)x=child(dst,x,c[col[k]]);
    assert(x<4);
    return x;
}
static U subset(U x,U y){
    if(x<BASE){assert(y<BASE);return !(x&~y);}
    if(x==y)return 1;
    Entry *e=slot(x,y);
    if(e->a==x&&e->b==y)return e->out;
    U n=length(dst,x);
    if(length(dst,y)>n)n=length(dst,y);
    for(U i=0;i<n;++i){
        if(!subset(child(dst,x,i),child(dst,y,i)))return 0;
    }
    *e=(Entry){x,y,1};
    return 1;
}
static U minimum(U x,int k,U mask){
    if(x<BASE)return x?0:100000;
    Entry *e=slot(x,mask);
    if(e->a==x&&e->b==mask)return e->out;
    U m=100000;
    for(U i=0;i<length(dst,x);i++){
        U cost=i*((mask>>col[k])&1)+minimum(child(dst,x,i),k+1,mask);
        if(cost<m)m=cost;
    }
    *e=(Entry){x,mask,m};
    return m;
}
/* Minimize the number of even heights subject to ONE forbidden value.
   Minimum costs occur in the explicit prefix or its first repetition. */
static U except(U x,int k,U which,U banned){
    if(x<BASE)return x?0:100000;
    Entry *e=slot(x,which);
    if(e->a==x&&e->b==which)return e->out;
    U m=100000;
    for(U i=0;i<length(dst,x)+2;i++){
        if((U)col[k]==which && i==banned)continue;
        U cost=i*(1-(col[k]&1))+except(child(dst,x,i),k+1,which,banned);
        if(cost<m)m=cost;
    }
    *e=(Entry){x,which,m};
    return m;
}
int main(void){
#ifdef NDEBUG
#error Enable assertions to check this proof
#endif
    U shortCount=0;
    U f=seed(0,0,0),f18=f;
    for(roundNo=1;roundNo<=20;roundNo++){
        U g=constant(0,(roundNo&1)?0:3);
        for(action=0;action<8;action++){
            memset(cache,0,sizeof cache);
            g=fold(f,g,0);
            if(dst->ptr>=450000)gc(&g,&f,&f18);
        }
        f=clear_empty(g,0);g=f;
        if(roundNo==18)f18=f;
        gc(&g,&f,&f18);
        if(roundNo==14||roundNo==16){
            memset(cache,0,sizeof cache);
            assert(minimum(f,0,255)==11);
        }
        if(!(roundNo&1)&&roundNo<=16){
            for(U L=5;L+3<roundNo;L+=2){
                U c[8]={L};
                assert(!(value(f,c)&1));
                ++shortCount;
            }
            if(roundNo==16){
                U w[8]={10,0,0,0,0,0,1,0};
                assert(value(f,w)&2);
            }
        }
        printf("%2u %u nodes  %u words  peak %u  maxlen %u\n",roundNo,dst->size,dst->ptr,peak,longest);fflush(stdout);
    }
    memset(known,0,sizeof known);
    U f0=seed(0,0,0);
    memset(cache,0,sizeof cache);
    assert(subset(f,f18));
    assert(subset(f18,f0));
    puts("PASS B20 <= B18 <= B0, both possible values of bit 3, all counts");
    memset(cache,0,sizeof cache);
    U even=minimum(f18,0,85),total=minimum(f18,0,255);
    assert(even==13 && total==15);
    printf("PASS B18 min even=%u, min total=%u\n",even,total);
    memset(cache,0,sizeof cache);
    assert(except(f18,0,0,13)>13);
    memset(cache,0,sizeof cache);
    assert(except(f18,0,7,2)>13);
    puts("PASS e=13 in B18 requires c0=13 and c7=2, min stacks B14 and B16 both 11");
    for(U z=1;z<=13;z+=2)for(U t=0;t<=longest+1;t+=2){
        U c[8]={z,t};
        assert(!(value(f18,c)&1));
    }
    printf("PASS B18 binary exclusions, %u short roots, B16 negative control\n",shortCount);
    return 0;
}
