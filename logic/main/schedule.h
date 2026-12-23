#pragma once
#include <stdbool.h>
#include "calendar_voice.h"
#include <stdint.h>
#include <time.h>

static inline bool auto_due(int interval,bool quiet,const struct tm *t)
{
    return interval && t->tm_year>=124 && t->tm_sec<4 &&
           t->tm_min%interval==0 && !(quiet && (t->tm_hour>=22 || t->tm_hour<7));
}

enum { BELL=0, TWENTY=20, THIRTY, FORTY, FIFTY, OH, OCLOCK, INTRO, QUARTER45 };
static inline int phrase(int hour,int minute,bool bell,uint8_t ids[8])
{
    int n=0;
    if(bell) ids[n++]=BELL;
    ids[n++]=INTRO;
    if(!hour) ids[n++]=ZERO_WORD;
    else n+=group_words(hour,ids+n);
    ids[n++]=hour==1?UNIT_HOUR:UNIT_HOURS;
    if(!minute) ids[n++]=ZERO_WORD;
    else n+=group_words(minute,ids+n);
    ids[n++]=minute==1?UNIT_MINUTE:UNIT_MINUTES;
    return n;
}
