ESP32-S3 Motion-Activated Door Cam

A power-efficient MJPEG live stream server written in C++ for the ESP32-S3.
The microcontroller stays in deep sleep and wakes up via a PIR motion sensor interrupt (ext0), connects to Wi-Fi, and streams live camera frames over HTTP before returning to sleep after 150 seconds.
Work in progress – core streaming and deep sleep cycle are functional.
