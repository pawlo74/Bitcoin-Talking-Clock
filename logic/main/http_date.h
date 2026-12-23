#pragma once
#include <stdio.h>
#include <string.h>
#include <time.h>
// Parse the GMT Date field from a verified HTTPS response, independent of BST.
static inline time_t http_date(const char *s){
    static const char months[]="JanFebMarAprMayJunJulAugSepOctNovDec";
    char mon[4],zone[4];
    int day,year,h,m,sec;
    if(!s || strlen(s)!=29 ||
       sscanf(s,"%*3s, %2d %3s %4d %2d:%2d:%2d %3s",&day,mon,&year,&h,&m,&sec,zone)!=7)return 0;
    const char *mo=strstr(months,mon);
    if(!mo||(mo-months)%3||strcmp(zone,"GMT")||year<2024||year>2099||
       h<0||h>23||m<0||m>59||sec<0||sec>59||day<1||day>31)return 0;
    int month=(mo-months)/3;
    static const int days[]={0,31,59,90,120,151,181,212,243,273,304,334};
    long total=(year-1970)*365+(year-1969)/4+days[month]+day-1+(month>1&&year%4==0);
    time_t epoch=(time_t)total*86400+h*3600+m*60+sec;
    struct tm check;
    return gmtime_r(&epoch,&check)&&check.tm_mday==day?epoch:0;
}
