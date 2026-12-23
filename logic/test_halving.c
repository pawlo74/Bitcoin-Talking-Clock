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
    assert(n>=1&&n<=16&&ids[n-1]==(b==1?ONE_REMAINS:BLOCKS_REMAIN));
    for(int i=0;i<n;i++)assert(ids[i]<ALL_CLIPS&&offsets[ids[i]+1]>offsets[ids[i]]);
 }
 puts("Halving and all 210000 phrases OK");
}
