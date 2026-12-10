#ifndef CONTROLE_WEB_HPP
#define CONTROLE_WEB_HPP

#include <WebServer.h>
#include <WiFi.h>

class ControleWeb {
    public:
        ControleWeb(const char *ssid, const char *password);
    private:
        // Adicione membros privados conforme necessário
};

#endif