#include "main/schedule.h"
#include "main/clips.h"
#include <assert.h>
#include <stdio.h>
int main(void){
    int modes[]={0,15,30,60};
    for(int j=0;j<4;j++)for(int quiet=0;quiet<=1;quiet++){
        int count=0;
        for(int n=0;n<1440;n++){
            struct tm t={.tm_year=126,.tm_hour=n/60,.tm_min=n%60};
            count+=auto_due(modes[j],quiet,&t);
            t.tm_sec=10;assert(!auto_due(modes[j],quiet,&t));
            uint8_t ids[8]={0};
            for(int bell=0;bell<2;bell++){
                int len=phrase(n/60,n%60,bell,ids);
                assert(len<=8 && ids[bell]==INTRO && ids[bell+1]==(n/60>20?20:n/60?n/60:ZERO_WORD));
                assert(ids[bell+2+(n/60>20)]==(n/60==1?UNIT_HOUR:UNIT_HOURS));
                assert(ids[len-1]==(n%60==1?UNIT_MINUTE:UNIT_MINUTES));
                if(bell)assert(ids[0]==0);
                for(int k=0;k<len;k++)assert(ids[k]<ALL_CLIPS && offsets[ids[k]+1]>offsets[ids[k]]);
            }
        }
        assert(count==(j?(quiet?900:1440)/modes[j]:0));
        printf("Interval %d quiet %d -> %d announcements per day\n",modes[j],quiet,count);
    }
}
