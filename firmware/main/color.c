#include "color.h"
static const char *names[COLOR_COUNT]={
    "Schwarz","Dunkelgrau","Grau","Hellgrau","Weiss",
    "Rot","Dunkelrot","Rosa","Pink","Orange","Braun","Dunkelbraun","Beige",
    "Gelb","Hellgelb","Gruen","Hellgruen","Dunkelgruen","Oliv",
    "Blau","Hellblau","Dunkelblau","Tuerkis","Violett"
};
const char *color_name(unsigned color) { return color<COLOR_COUNT?names[color]:"Unbekannt"; }
unsigned color_rgb(uint8_t r,uint8_t g,uint8_t b)
{
    unsigned hi=r>g?r:g; if(b>hi)hi=b;
    unsigned lo=r<g?r:g; if(b<lo)lo=b;
    float v=hi/255.0f;
    float s=hi?(hi-lo)/(float)hi:0;
    if(v<0.13f)return 0;
    if(s<0.16f) {
        if(v<0.30f)return 1;
        if(v<0.60f)return 2;
        if(v<0.86f)return 3;
        return 4;
    }
    float d=(float)(hi-lo),h;
    if(hi==r)h=60.0f*((float)g-b)/d;
    else if(hi==g)h=120.0f+60.0f*((float)b-r)/d;
    else h=240.0f+60.0f*((float)r-g)/d;
    if(h<0)h+=360.0f;
    if(h<15 || h>=345) {
        if(v<0.48f)return 6;
        if(s<0.45f && v>0.65f)return 7;
        return 5;
    }
    if(h<45) {
        if(v<0.30f)return 11;
        if(v<0.68f)return 10;
        if(s<0.48f)return 12;
        return 9;
    }
    if(h<70) {
        if(v<0.60f)return 18;
        return s<0.45f?14:13;
    }
    if(h<165) {
        if(v<0.40f)return 17;
        if(v>0.72f && s<0.65f)return 16;
        return 15;
    }
    if(h<195)return 22;
    if(h<260) {
        if(v<0.43f)return 21;
        if(v>0.72f && s<0.65f)return 20;
        return 19;
    }
    if(h<300)return 23;
    return (s<0.45f && v>0.65f)?7:8;
}
unsigned color_center(const uint8_t *rgb,size_t width,size_t height,unsigned *agreement)
{
    if(agreement)*agreement=0;
    if(!rgb || width<4 || height<4 || width>4096 || height>4096)return COLOR_UNKNOWN;
    unsigned votes[COLOR_COUNT]={0},total=0;
    for(size_t y=height/4;y<3*height/4;++y)
        for(size_t x=width/4;x<3*width/4;++x) {
            const uint8_t *p=rgb+3*(y*width+x);
            ++votes[color_rgb(p[0],p[1],p[2])];++total;
        }
    unsigned best=0;
    for(unsigned i=1;i<COLOR_COUNT;++i)if(votes[i]>votes[best])best=i;
    unsigned percentage=100*votes[best]/total;
    if(agreement)*agreement=percentage;
    return percentage>=60?best:COLOR_UNKNOWN;
}
