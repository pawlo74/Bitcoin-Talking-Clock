#pragma once
#include "calendar_voice.h"
static inline unsigned remaining_blocks(const char *s,time_t date,time_t now){
    if(now<1704067200 || date<now-120 || date>now+10 || *s=='0')return 0;
    unsigned h=0;
    while(*s>='0'&&*s<='9'){
        if(h>=1000000)return 0;
        h=h*10+*s++-'0';
    }
    while(*s=='\r'||*s=='\n')s++;
    if(*s||h<840000||h>=33u*210000u)return 0;
    return 210000u-h%210000u;
}
static inline int halving_words(unsigned b,uint8_t ids[16]){
    if(!b||b>210000)return 0;
    if(b==1){ids[0]=ONE_REMAINS;return 1;}
    int n=0;
    if(b>=1000){
        n+=group_words(b/1000,ids);
        ids[n++]=BTC_THOUSAND;
    }
    n+=group_words(b%1000,ids+n);
    ids[n++]=BLOCKS_REMAIN;
    return n;
}
