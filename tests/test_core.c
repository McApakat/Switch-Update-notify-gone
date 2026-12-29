#include <assert.h>
#include <stdio.h>
#include "../source/core.h"
int main(void){
  VerEntry l[]={{0x1000,5,5},{0x010051F0207B2000,262144,196608},{0x010051F0207B2800,262144,262144},{0x010051F0207B3000,9,9}};
  uint64_t t=0x010051F0207B2000;
  assert(known_version(l,4,t)==262144); assert(known_version(l,4,0x42)==0);
  assert(clamp_version(l,4,t,196608)==2);
  assert(l[1].version==196608&&l[1].required==196608&&l[2].version==196608&&l[2].required==196608);
  assert(l[0].version==5&&l[3].version==9&&l[3].required==9);
  assert(clamp_version(l,4,t,196608)==0); puts("ok"); }
