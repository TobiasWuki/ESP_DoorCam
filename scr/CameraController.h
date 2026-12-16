#pragma once
#include <WebServer.h> // Der offizielle Espressif-Server!
#include "CameraStream.h"

class CameraController {
public:
    CameraController();
    void loop();

private:
    WebServer _server; // Ganz normaler Standard-Server
    CameraStream _cam;
};

