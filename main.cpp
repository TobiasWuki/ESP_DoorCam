#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <esp_camera.h>

const char* ssid = "YOUR_WLAN";
const char* password = "YOUR_PASSWD";

WebServer server(80);

#define PIR_PIN GPIO_NUM_8

void handle_index() {
    String html = "<!DOCTYPE html><html><head>";
    html += "<meta name='viewport' content='width=device-width, initial-scale=1.0'>";
    html += "<title>Smart Door Cam</title>";
    html += "<style>";
    html += "body { font-family: Arial, sans-serif; text-align: center; background: #222; color: #fff; margin: 0; padding: 20px; }";
    html += "h1 { color: #00ffcc; font-size: 24px; }";

    html += ".video-container { transform: rotate(180deg); margin: 20px auto; max-width: 100%; border: 3px solid #00ffcc; border-radius: 8px; overflow: hidden; display: inline-block; }";
    html += "img { display: block; max-width: 100%; height: auto; }";
    //html += ".btn { background: #ff3333; color: white; border: none; padding: 15px 30px; font-size: 18px; border-radius: 5px; cursor: pointer; text-decoration: none; display: inline-block; margin-top: 20px; box-shadow: 0 4px #990000; }";
    //html += ".btn:active { box-shadow: 0 2px #990000; transform: translateY(2px); }";
    html += "</style></head><body>";
    html += "<h1>Smart Door Cam</h1>";
    html += "<div class='video-container'><img src='/stream'></div><br>";
   // html += "<a href='/shutdown' class='btn'>Stream beenden & schlafen</a>";
    html += "</body></html>";
    
    server.send(200, "text/html", html);
}


void handle_stream() {
    WiFiClient client = server.client();
    client.print("HTTP/1.1 200 OK\r\nContent-Type: multipart/x-mixed-replace; boundary=frame\r\n\r\n");

    unsigned long startZeit = millis();

    while (client.connected()) {

        if (millis() - startZeit > 100000) {
            client.stop();
            Serial.println("\n>>> 100 SEKUNDEN UM! SCHLIESSE SERVER... <<<");
            

            esp_sleep_enable_ext0_wakeup(PIR_PIN, 1); 


            pinMode(21, OUTPUT); pinMode(43, OUTPUT);
            digitalWrite(21, LOW); digitalWrite(43, LOW);
            
            esp_deep_sleep_start();
        }

        camera_fb_t * fb = esp_camera_fb_get();
        if (!fb) break;

        client.printf("--frame\r\nContent-Type: image/jpeg\r\nContent-Length: %d\r\n\r\n", fb->len);
        client.write(fb->buf, fb->len);
        client.print("\r\n");
        
        esp_camera_fb_return(fb);
        yield();
        delay(1);
    }
}

// TODO: Implement manual shutdown button to trigger deep sleep immediately

// void handle_shutdown() {
//     server.send(200, "text/html", "<!DOCTYPE html><html><head><meta charset='UTF-8'></head><body style='background:#222;color:#fff;text-align:center;font-family:Arial;'><h1>Gute Nacht!</h1><p>Kamera geht in Deep Sleep.</p></body></html>");
//     delay(1000); // Dem Server Zeit geben, die Bestätigung ans Handy zu senden
    
//     Serial.println("\n>>> BUTTON GEKLICKT! GEHE SOFORT SCHLAFEN... <<<");
//     pinMode(21, OUTPUT); pinMode(43, OUTPUT);
//     digitalWrite(21, LOW); digitalWrite(43, LOW);
//     esp_deep_sleep_start(); // Sofortiger Tiefschlaf!
// }

void setup() {
    Serial.begin(115200);
    delay(4000); 
    Serial.println("\n>>> SMART-START <<<");

    camera_config_t config;
    config.ledc_channel = LEDC_CHANNEL_0; config.ledc_timer = LEDC_TIMER_0;
    config.pin_d0 = 15; config.pin_d1 = 17; config.pin_d2 = 18; config.pin_d3 = 16;
    config.pin_d4 = 14; config.pin_d5 = 12; config.pin_d6 = 11; config.pin_d7 = 48;
    config.pin_xclk = 10; config.pin_pclk = 13; config.pin_vsync = 38; config.pin_href = 47;
    config.pin_sccb_sda = 40; config.pin_sccb_scl = 39; config.pin_pwdn = -1; config.pin_reset = -1;
    config.xclk_freq_hz = 20000000;
    config.frame_size = FRAMESIZE_VGA;
    config.pixel_format = PIXFORMAT_JPEG;
    config.jpeg_quality = 12;
    config.fb_count = 2;
    config.fb_location = CAMERA_FB_IN_PSRAM;
    config.grab_mode = CAMERA_GRAB_WHEN_EMPTY;

    esp_camera_init(&config);
    // D4 verbinden
    pinMode(PIR_PIN, INPUT);

    WiFi.begin(ssid, password);
    while (WiFi.status() != WL_CONNECTED) {
        delay(100);
    }

    server.begin();
    

    server.on("/", HTTP_GET, handle_index);          // Die neue Startseite unter http://192.168.1.200
    server.on("/stream", HTTP_GET, handle_stream);    // Der Video-Stream
    //server.on("/shutdown", HTTP_GET, handle_shutdown);// Der Schlaf-Befehl
}

void loop() {
    server.handleClient();
    delay(1);
}
