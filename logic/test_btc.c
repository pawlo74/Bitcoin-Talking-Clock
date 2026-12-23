#include "main/quote.h"
#include "main/clips.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
static void test(const char *s,unsigned value){
    char buf[512];
    snprintf(buf,sizeof buf,"{\"last\":\"%s\",\"timestamp\":\"1798054883\"}",s);
    assert(parse_quote(buf,1798054883)==value);
}
int main(void){
 char body[1536]={0};
 FILE *f=fopen("ticker.json","r");assert(f&&fread(body,1,sizeof(body)-1,f));fclose(f);
 assert(parse_quote(body,1798054883)==47067);
 assert(!parse_quote(body,1798055004));
 assert(!parse_quote(body,1798054872));
 assert(!parse_quote("{}",1798054883));
 assert(!parse_quote("bad input",1798054883));
 test("123456.50",123457);test("99999.99",100000);test("100000.49",100000);
 test("NaN",0);test("1e5",0);test("42.4USD",0);test("-1",0);test("0",0);test("234.",0);test("1000000000",0);
 uint8_t out[16];
 unsigned expected[]={28,22,7,30,32,7,31};
 int len=quote_words(47067,out);assert(len==7);
 for(int i=0;i<len;i++)assert(out[i]==expected[i]);
 for(unsigned price=2;price<=1000000;price++){
  int n=quote_words(price,out);
  assert(n>=3 && n<=16 && out[0]==BTC_INTRO && out[n-1]==BTC_DOLLARS);
  for(int k=0;k<n;k++)assert(out[k] && out[k]<BTC_CLIPS && offsets[out[k]]<offsets[out[k]+1]);
 }
 assert(quote_words(999999999,out)==16);
 puts("BTC parser, rounding, age and phrase tests passed");
}
