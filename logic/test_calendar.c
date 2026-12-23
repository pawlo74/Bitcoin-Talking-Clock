#include "main/schedule.h"
#include "main/clips.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void){
 uint8_t ids[16];
 int days=0;
 for(time_t sec=1704067200;sec<4102444800LL;sec+=86400){
  struct tm t=*gmtime(&sec);
  int n=date_words(&t,ids);
  assert(n>=6&&n<=10&&ids[n-1]==YEAR_END);
  for(int i=0;i<n;i++)assert(ids[i]<ALL_CLIPS&&offsets[ids[i]+1]>offsets[ids[i]]);
  int d=0;
  for(int i=4;i<n-1;i++){
   int v=ids[i];
   if(v>=ONE_HUNDRED_AND && v<=THREE_HUNDRED_AND)d=(v-ONE_HUNDRED_AND+1)*100;
   else if(v==BTC_HUNDRED)d*=100;
   else if(v!=AND_WORD)d+=v<20?v:v<24?(v-18)*10:(v-BTC_SIXTY+6)*10;
  }
  assert(d==t.tm_yday+1);
  if(!t.tm_mon&&t.tm_mday==1)assert(d==1);
  if(t.tm_mon==1&&t.tm_mday==29)assert(d==60);
  if(t.tm_year==126&&t.tm_mon==11&&t.tm_mday==23){
   uint8_t ref[]={40,66,86,87,THREE_HUNDRED_AND,23,7,89};
   assert(n==sizeof ref&&!memcmp(ref,ids,n));
  }
  days++;
 }
 uint8_t ref[]={0,26,20,UNIT_HOURS,11,UNIT_MINUTES};
 assert(phrase(20,11,1,ids)==6&&!memcmp(ids,ref,6));
 printf("%d calendar days OK\n",days);
}
