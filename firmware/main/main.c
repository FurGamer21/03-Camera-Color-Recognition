#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "driver/uart.h"
#include "color.h"
#include "jpeg_decoder.h"
#include "esp_camera.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static int setting(sensor_t *s,const char *key,int v,int *gain)
{
    if(!strcmp(key,"saturation") && v>=-4 && v<=4)return s->set_saturation(s,v);
    if(!strcmp(key,"sharpness") && v>=-3 && v<=3)return s->set_sharpness(s,v);
    if(!strcmp(key,"brightness") && v>=-3 && v<=3)return s->set_brightness(s,v);
    if(!strcmp(key,"contrast") && v>=-3 && v<=3)return s->set_contrast(s,v);
    if(!strcmp(key,"denoise") && v>=0 && v<=8)return s->set_denoise(s,v);
    if(!strcmp(key,"quality") && v>=10 && v<=40)return s->set_quality(s,v);
    if(!strcmp(key,"wb_mode") && v>=0 && v<=4)return s->set_wb_mode(s,v);
    if(!strcmp(key,"exposure_auto") && (v==0 || v==1))return s->set_exposure_ctrl(s,v);
    if(!strcmp(key,"mirror") && (v==0 || v==1))return s->set_hmirror(s,v);
    if(!strcmp(key,"flip") && (v==0 || v==1))return s->set_vflip(s,v);
    if(!strcmp(key,"color_gain") && v>=100 && v<=250) { *gain=v;return 0; }
    return -1;
}
static void boost_rgb(uint8_t *rgb,size_t count,int gain)
{
    if(gain==100)return;
    for(size_t i=0;i<count;i+=3) {
        int gray=(299*rgb[i]+587*rgb[i+1]+114*rgb[i+2]+500)/1000;
        for(unsigned j=0;j<3;++j) {
            int boosted=gray+((int)rgb[i+j]-gray)*gain/100;
            rgb[i+j]=(uint8_t)(boosted<0?0:boosted>255?255:boosted);
        }
    }
}

void app_main(void)
{
    // Pin mapping selected by SunFounder's camera example: AI_THINKER.
    camera_config_t cfg = {
        .pin_pwdn=32, .pin_reset=-1, .pin_xclk=0,
        .pin_sccb_sda=26, .pin_sccb_scl=27,
        .pin_d0=5, .pin_d1=18, .pin_d2=19, .pin_d3=21,
        .pin_d4=36, .pin_d5=39, .pin_d6=34, .pin_d7=35,
        .pin_vsync=25, .pin_href=23, .pin_pclk=22,
        .xclk_freq_hz=20000000, .ledc_timer=LEDC_TIMER_0,
        .ledc_channel=LEDC_CHANNEL_0, .pixel_format=PIXFORMAT_JPEG,
        .frame_size=FRAMESIZE_QVGA, .jpeg_quality=20, .fb_count=2,
        .fb_location=CAMERA_FB_IN_DRAM, .grab_mode=CAMERA_GRAB_LATEST,
    };
    esp_err_t err=esp_camera_init(&cfg);
    if(err!=ESP_OK) {
        ESP_LOGE("camera_test","CAMERA_INIT_FAILED %s",esp_err_to_name(err));
        return;
    }
    sensor_t *sensor=esp_camera_sensor_get();
    ESP_ERROR_CHECK(uart_driver_install(UART_NUM_0,256,0,0,NULL,0));
    fflush(stdout);
    ESP_ERROR_CHECK(uart_set_baudrate(UART_NUM_0,921600));
    int saturation=1,color_gain=100;
    if(sensor->set_saturation(sensor,saturation)!=0)saturation=0;
    ESP_LOGI("camera_test","CAMERA_READY PID=0x%04x",sensor->id.PID);
    vTaskDelay(pdMS_TO_TICKS(2000));
    unsigned sequence=0,previous=COLOR_UNKNOWN,streak=0;
    uint8_t *rgb=malloc(80*60*3);
    if(!rgb) { ESP_LOGE("color","RGB allocation failed");return; }
    char command[64];unsigned used=0;
    for(;;) {
        uint8_t input;
        while(uart_read_bytes(UART_NUM_0,&input,1,0)>0) {
            if(input=='\n') {
                command[used]=0;int requested;char key[24];
                if(sscanf(command,"SET %23s %d",key,&requested)==2) {
                    int applied=setting(sensor,key,requested,&color_gain);
                    if(applied==0) {
                        saturation=sensor->status.saturation;previous=COLOR_UNKNOWN;streak=0;
                    }
                    printf("ACK %s %d %d\n",key,requested,applied);fflush(stdout);
                }
                used=0;
            } else if(used<sizeof(command)-1)command[used++]=(char)input;
            else used=0;
        }
        camera_fb_t *frame=esp_camera_fb_get();
        if(!frame) { ESP_LOGE("camera_test","FRAME_FAILED"); }
        else {
            esp_jpeg_image_cfg_t decode={
                .indata=frame->buf,.indata_size=frame->len,
                .outbuf=rgb,.outbuf_size=80*60*3,
                .out_format=JPEG_IMAGE_FORMAT_RGB888,.out_scale=JPEG_IMAGE_SCALE_1_4,
            };
            esp_jpeg_image_output_t info={0};
            unsigned agreement=0,current=COLOR_UNKNOWN;
            esp_err_t decoded=esp_jpeg_decode(&decode,&info);
            if(decoded==ESP_OK && info.width==80 && info.height==60) {
                boost_rgb(rgb,80*60*3,color_gain);
                current=color_center(rgb,info.width,info.height,&agreement);
            }
            if(current==previous) { if(streak<3)++streak; }
            else {previous=current;streak=1;}
            if(decoded!=ESP_OK)ESP_LOGW("color","DECODE_FAILED %s",esp_err_to_name(decoded));
            fflush(stdout);
            char header[160];
            int length=snprintf(header,sizeof(header),"FRAME %u %u %u %u %s %s %u %u %d %d\n",
                ++sequence,(unsigned)frame->len,(unsigned)frame->width,(unsigned)frame->height,
                color_name(streak>=3?current:COLOR_UNKNOWN),color_name(current),agreement,streak,saturation,color_gain);
            uart_write_bytes(UART_NUM_0,header,length);
            uart_write_bytes(UART_NUM_0,frame->buf,frame->len);
            uart_write_bytes(UART_NUM_0,"\n",1);
            esp_camera_fb_return(frame);
        }
        vTaskDelay(1);
    }
}
