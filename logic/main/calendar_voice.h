#pragma once
#include "quote.h"
enum { SUNDAY_ON=BTC_CLIPS, FIRST_THE=SUNDAY_ON+7, JAN_OF=FIRST_THE+31,
       ITS_DAY=JAN_OF+12, AND_WORD, YEAR_END, ZERO_WORD, HUNDRED_HOURS, UNIT_HOUR, UNIT_HOURS, UNIT_MINUTE, UNIT_MINUTES, BLOCKS_REMAIN, ONE_REMAINS, ONE_HUNDRED_AND, TWO_HUNDRED_AND, THREE_HUNDRED_AND, ALL_CLIPS };
static inline int date_words(const struct tm *t, uint8_t out[16]){
    if((unsigned)t->tm_wday>6 || (unsigned)t->tm_mon>11 ||
       t->tm_mday<1 || t->tm_mday>31 || (unsigned)t->tm_yday>365)return 0;
    int n=0;
    out[n++]=SUNDAY_ON+t->tm_wday;
    out[n++]=FIRST_THE+t->tm_mday-1;
    out[n++]=JAN_OF+t->tm_mon;
    out[n++]=ITS_DAY;
    unsigned d=t->tm_yday+1;
    if(d>=100 && d<=366 && d%100){
        out[n++]=ONE_HUNDRED_AND+d/100-1;
        d%=100;
    }
    n+=group_words(d,out+n);
    out[n++]=YEAR_END;
    return n;
}
