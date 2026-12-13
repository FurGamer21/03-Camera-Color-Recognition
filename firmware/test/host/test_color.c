#ifdef NDEBUG
#undef NDEBUG
#endif
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "color.h"
int main(void)
{
    const unsigned char anchors[24][3]={
        {0,0,0},{50,50,50},{110,110,110},{190,190,190},{250,250,250},
        {255,0,0},{100,0,0},{255,180,200},{255,0,150},{255,128,0},
        {140,75,25},{65,35,10},{240,210,165},{255,230,0},{255,250,180},
        {0,180,0},{150,240,150},{0,80,0},{100,100,0},
        {0,0,255},{150,190,255},{0,0,90},{0,200,190},{160,0,255}
    };
    for(unsigned i=0;i<24;++i) {
        unsigned got=color_rgb(anchors[i][0],anchors[i][1],anchors[i][2]);
        if(got!=i)printf("anchor %u expected %s got %s\n",i,color_name(i),color_name(got));
        assert(got==i);
    }
    unsigned char rgb[8*8*3];
    for(unsigned i=0;i<64;++i)memcpy(rgb+3*i,anchors[19],3);
    unsigned confidence=0;
    assert(color_center(rgb,8,8,&confidence)==19 && confidence==100);
    for(unsigned y=2;y<6;++y)for(unsigned x=2;x<6;++x)
        memcpy(rgb+3*(8*y+x),anchors[(x+y)%2?5:15],3);
    assert(color_center(rgb,8,8,&confidence)==COLOR_UNKNOWN && confidence==50);
    assert(color_center(NULL,8,8,&confidence)==COLOR_UNKNOWN && confidence==0);
    assert(color_center(rgb,0,8,&confidence)==COLOR_UNKNOWN);
    assert(strcmp(color_name(99),"Unbekannt")==0);
    puts("PASS: 24 RGB anchors, center ROI, mixed colors, invalid input");
}
