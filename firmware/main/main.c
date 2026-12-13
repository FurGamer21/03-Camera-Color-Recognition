#include <stdio.h>
#include <stdlib.h>
#include "driver/uart.h"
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
    ESP_ERROR_CHECK(uart_driver_install(UART_NUM_0,256,0,0,NULL,0));
    fflush(stdout);
    ESP_ERROR_CHECK(uart_set_baudrate(UART_NUM_0,921600));
    int saturation=1;
    if(sensor->set_saturation(sensor,saturation)!=0)saturation=0;
    ESP_LOGI("camera_test","CAMERA_READY PID=0x%04x",sensor->id.PID);
    vTaskDelay(pdMS_TO_TICKS(2000));
    unsigned sequence=0,previous=COLOR_UNKNOWN,streak=0;
    uint8_t *rgb=malloc(80*60*3);
    if(!rgb) { ESP_LOGE("color","RGB allocation failed");return; }
    char command[32];unsigned used=0;
    for(;;) {
        uint8_t input;
        while(uart_read_bytes(UART_NUM_0,&input,1,0)>0) {
            if(input=='\n') {
                command[used]=0;int requested;
                if(sscanf(command,"SAT %d",&requested)==1 && requested>=-4 && requested<=4) {
                    if(sensor->set_saturation(sensor,requested)==0) {
                        saturation=requested;previous=COLOR_UNKNOWN;streak=0;
                    }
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
            if(decoded==ESP_OK && info.width==80 && info.height==60)
                current=color_center(rgb,info.width,info.height,&agreement);
            if(current==previous) { if(streak<3)++streak; }
            else {previous=current;streak=1;}
            if(decoded!=ESP_OK)ESP_LOGW("color","DECODE_FAILED %s",esp_err_to_name(decoded));
            fflush(stdout);
            char header[160];
            int length=snprintf(header,sizeof(header),"FRAME %u %u %u %u %s %s %u %u %d\n",
                ++sequence,(unsigned)frame->len,(unsigned)frame->width,(unsigned)frame->height,
                color_name(streak>=3?current:COLOR_UNKNOWN),color_name(current),agreement,streak,saturation);
            uart_write_bytes(UART_NUM_0,header,length);
            uart_write_bytes(UART_NUM_0,frame->buf,frame->len);
            uart_write_bytes(UART_NUM_0,"\n",1);
            esp_camera_fb_return(frame);
        }
        vTaskDelay(pdMS_TO_TICKS(20));
    }
}
