#pragma once
#include <stdint.h>
#include <limits.h>
#include <time.h>
#include "cJSON.h"

// Indexes 0..27 are shared with the talking clock.
enum { BTC_INTRO=28, BTC_HUNDRED, BTC_THOUSAND, BTC_DOLLARS, BTC_SIXTY,
       BTC_SEVENTY, BTC_EIGHTY, BTC_NINETY, BTC_MILLION, BTC_CLIPS };
static inline int group_words(unsigned x,uint8_t *out){
    int n=0;
    if(x>=100){out[n++]=x/100;out[n++]=BTC_HUNDRED;x%=100;}
    if(x>=20){
        out[n++]=x>=60?BTC_SIXTY+x/10-6:20+x/10-2;
        x%=10;
    }
    if(x)out[n++]=x;
    return n;
}
static inline int quote_words(unsigned value,uint8_t out[16]){
    if(value<2||value>999999999)return 0;
    int n=0;
    out[n++]=BTC_INTRO;
    if(value>=1000000){
        n+=group_words(value/1000000,out+n);
        out[n++]=BTC_MILLION;
        value%=1000000;
    }
    if(value>=1000){
        n+=group_words(value/1000,out+n);
        out[n++]=BTC_THOUSAND;
        value%=1000;
    }
    n+=group_words(value,out+n);
    out[n++]=BTC_DOLLARS;
    return n;
}
static inline unsigned parse_quote(const char *body,time_t now){
    cJSON *root=cJSON_ParseWithOpts(body,NULL,1);
    if(!root)return 0;
    const char *p=cJSON_GetStringValue(cJSON_GetObjectItemCaseSensitive(root,"last"));
    const char *ts=cJSON_GetStringValue(cJSON_GetObjectItemCaseSensitive(root,"timestamp"));
    unsigned price=0,result=0;
    int64_t stamp=0;
    if(!p||!ts||!*ts||*p<'0'||*p>'9')goto done;
    while(*ts){
        if(*ts<'0'||*ts>'9'||stamp>999999999LL)goto done;
        stamp=stamp*10+*ts++-'0';
    }
    if(now<1704067200||stamp<now-120||stamp>now+10)goto done;
    while(*p>='0'&&*p<='9'){
        if(price>99999999)goto done;
        price=price*10+*p++-'0';
    }
    if(*p=='.'){
        ++p;
        if(*p<'0'||*p>'9')goto done;
        if(*p>='5')price++;
        while(*p>='0'&&*p<='9')++p;
    }
    if(!*p&&price>=2&&price<=999999999)result=price;
done:
    cJSON_Delete(root);
    return result;
}
