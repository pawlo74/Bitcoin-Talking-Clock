#include "main/http_date.h"
#include <assert.h>
int main(void){
 assert(http_date("Wed, 23 Dec 2026 12:00:00 GMT")==1798027200);
 assert(http_date("Thu, 29 Feb 2024 00:00:00 GMT")==1709164800);
 assert(http_date("Mon, 01 Jul 2024 12:00:00 GMT")==1719835200);
 assert(http_date("Wed, 31 Feb 2027 12:00:00 GMT")==0);
 assert(!http_date("not a date"));
 puts("HTTP date tests OK");
}
