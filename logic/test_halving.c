#include "main/halving.h"
#include "main/clips.h"
#include <assert.h>
#include <stdio.h>
int main(void){
 time_t t=1800000000;
 assert(remaining_blocks("981341",t,t)==68659);
 assert(remaining_blocks("1049999\n",t,t)==1);
 assert(remaining_blocks("1050000",t,t)==210000);
 assert(remaining_blocks("1050001",t,t)==209999);
 assert(!remaining_blocks("981341",t-121,t));
 assert(!remaining_blocks("981341x",t,t));
 assert(!remaining_blocks("",t,t));
 assert(!remaining_blocks("981341",0,t));
 uint8_t ids[16];
 for(unsigned b=1;b<=210000;b++){
    int n=halving_words(b,ids);
    assert(n>=2&&n<=16&&ids[0]==BLOCKS_INTRO);
    if(b==1)assert(n==2&&ids[1]==1);
    unsigned total=0,part=0;
    for(int k=1;k<n;k++){unsigned v=ids[k];if(v==BTC_THOUSAND){total=part*1000;part=0;}else if(v==BTC_HUNDRED)part*=100;else if(v<20)part+=v;else if(v<=23)part+=(v-18)*10;else {assert(v>=BTC_SIXTY&&v<=BTC_NINETY);part+=(v-BTC_SIXTY+6)*10;}}
    assert(total+part==b);
    for(int k=1;k<n;k++)assert(ids[k]>0&&ids[k]<BTC_CLIPS&&ids[k]!=BTC_DOLLARS&&ids[k]!=BTC_INTRO);
    for(int i=0;i<n;i++)assert(ids[i]<ALL_CLIPS&&offsets[ids[i]+1]>offsets[ids[i]]);
 }
 puts("Halving and all 210000 phrases OK");
}
