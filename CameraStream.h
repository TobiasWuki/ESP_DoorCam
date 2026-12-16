#pragma once
#include <esp_camera.h>
#include <WebServer.h>

class CameraStream {
public:
    CameraStream(WebServer& server);
    bool cameraInit();
    void startStream();

private:
    WebServer& _server;
};
