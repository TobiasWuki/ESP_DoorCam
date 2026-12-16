#include "CameraStream.h"
#include <Arduino.h>

CameraStream::CameraStream(WebServer& server) : _server(server) {}

bool CameraStream::cameraInit() {
    camera_config_t config;
    config.ledc_channel = LEDC_CHANNEL_0;
    config.ledc_timer = LEDC_TIMER_0;
    config.pin_d0 = 15;
    config.pin_d1 = 17;
    config.pin_d2 = 18;
    config.pin_d3 = 16;
    config.pin_d4 = 14;
    config.pin_d5 = 12;
    config.pin_d6 = 11;
    config.pin_d7 = 48;
    config.pin_xclk = 10;
    config.pin_pclk = 13;
    config.pin_vsync = 38;
    config.pin_href = 47;
    config.pin_sccb_sda = 40;
    config.pin_sccb_scl = 39;
    config.pin_pwdn = -1;
    config.pin_reset = -1;
    
    config.xclk_freq_hz = 20000000;
    config.frame_size = FRAMESIZE_VGA;
    config.pixel_format = PIXFORMAT_JPEG;
    config.jpeg_quality = 12;
    
    config.fb_count = 2;
    config.fb_location = CAMERA_FB_IN_PSRAM;
    config.grab_mode = CAMERA_GRAB_WHEN_EMPTY;

    esp_err_t err = esp_camera_init(&config);
    return (err == ESP_OK);
}

void CameraStream::startStream() {
    _server.on("/stream", HTTP_GET, [this]() {
        WiFiClient client = _server.client();
        
        // initialize endless video stream
        client.print("HTTP/1.1 200 OK\r\nGroup: 0\r\nContent-Type: multipart/x-mixed-replace; boundary=frame\r\n\r\n");

        while (client.connected()) {
            camera_fb_t * fb = esp_camera_fb_get();
            if (!fb) break;

            // Header 
            client.printf("--frame\r\nContent-Type: image/jpeg\r\nContent-Length: %d\r\n\r\n", fb->len);
            
            client.write(fb->buf, fb->len);
            client.print("\r\n");

            esp_camera_fb_return(fb);

            
            yield();
            delay(1);
        }
    });
}
