#include <stdio.h>
#include <stdlib.h>
#include "color.h"
#include "jpeg_decoder.h"
#include "esp_camera.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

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
        .frame_size=FRAMESIZE_QVGA, .jpeg_quality=20, .fb_count=1,
        .fb_location=CAMERA_FB_IN_DRAM, .grab_mode=CAMERA_GRAB_WHEN_EMPTY,
    };
    esp_err_t err=esp_camera_init(&cfg);
    if(err!=ESP_OK) {
        ESP_LOGE("camera_test","CAMERA_INIT_FAILED %s",esp_err_to_name(err));
        return;
    }
    sensor_t *sensor=esp_camera_sensor_get();
    ESP_LOGI("camera_test","CAMERA_READY PID=0x%04x",sensor->id.PID);
    vTaskDelay(pdMS_TO_TICKS(2000));
    unsigned sequence=0,previous=COLOR_UNKNOWN,streak=0;
    uint8_t *rgb=malloc(80*60*3);
    if(!rgb) { ESP_LOGE("color","RGB allocation failed");return; }
    for(;;) {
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
            if(decoded==ESP_OK && info.width==80 && info.height==60)
                current=color_center(rgb,info.width,info.height,&agreement);
            if(current==previous) { if(streak<3)++streak; }
            else {previous=current;streak=1;}
            if(decoded!=ESP_OK)ESP_LOGW("color","DECODE_FAILED %s",esp_err_to_name(decoded));
            printf("COLOR %u name=%s candidate=%s agreement=%u%% stable=%u\n",++sequence,
                   color_name(streak>=3?current:COLOR_UNKNOWN),color_name(current),agreement,streak);
            // Same sequence number pairs this JPEG with its color result on the PC.
            printf("JPEG_BEGIN %u %u %u %u\n",sequence,(unsigned)frame->len,
                   (unsigned)frame->width,(unsigned)frame->height);
            const char digits[]="0123456789abcdef";
            char hex[129];
            for(size_t offset=0;offset<frame->len;offset+=64) {
                size_t n=frame->len-offset;if(n>64)n=64;
                for(size_t i=0;i<n;++i) {
                    unsigned byte=frame->buf[offset+i];
                    hex[2*i]=digits[byte>>4];hex[2*i+1]=digits[byte&15];
                }
                hex[2*n]=0;printf("JPEG_DATA %s\n",hex);
            }
            printf("JPEG_END %u\n",sequence);
            fflush(stdout);
            esp_camera_fb_return(frame);
        }
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}
