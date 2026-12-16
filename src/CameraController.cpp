#include "spyBrain.h"
#include "CameraStream.h"
#include "utils.h"
#include <WiFi.h>

// Konstruktor initialisiert den Server auf Port 80
spyBrain::spyBrain() : _server(80), _jeffrey(_server) {}

void spyBrain::loop() {
    delay(1000);
    Serial.println("\n>>> GEHIRN GESTARTET <<<");

    Serial.print("1. Lerne Sandman-Pins an... ");
    utils::sandman::init();
    Serial.println("ERLEDIGT!");

    Serial.print("2. Kamera-Hardware initialisieren... ");
    _jeffrey.cameraInit();
    Serial.println("ERLEDIGT!");

    WiFi.mode(WIFI_STA);
    Serial.print("4. Versuche Einwahl in WLAN... ");
    WiFi.begin("TP_Link_53DD", "41891445");

    while (WiFi.status() != WL_CONNECTED) {
        delay(100); 
    }
    
    Serial.println("\n[ERFOLG] Mit WLAN verbunden!");
    Serial.print("--> Stream verfügbar unter: http://");
    Serial.print(WiFi.localIP());
    Serial.println("/stream");


    Serial.print("5. Starte Webserver... ");
    _server.begin(); 
    Serial.println("ERLEDIGT!");


    Serial.print("6. Registriere Kamera-Stream... ");
    _jeffrey.startStream(); 
    Serial.println("ERLEDIGT!");


    Serial.println(">>> START IN DIE 150-SEKUNDEN-SCHLEIFE <<<");
    unsigned long startZeit = millis();

    while(true) {

        _server.handleClient();

        unsigned long vergangeneZeit = millis() - startZeit;
        if(vergangeneZeit > 150000) {
            _server.stop(); 
            delay(500);
            utils::sandman::sleepy();
        }
        
        yield();  
        delay(1); 
    }
}
