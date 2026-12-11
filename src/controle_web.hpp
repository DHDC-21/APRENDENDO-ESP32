#ifndef CONTROLE_WEB_HPP
#define CONTROLE_WEB_HPP

#include <WebServer.h>
#include <WiFi.h>

class ControleWeb {
    public:
        ControleWeb(const char *ssid, const char *password);
        void begin();
        void handleClient();


    private:
        const char *ssid;
        const char *password;
        WebServer server;
        bool filesystemReady = false;
        bool ledState = false;
        String joystickCommand = "stop";

        void paginaWeb();
};

#endif