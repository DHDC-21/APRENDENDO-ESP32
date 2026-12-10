#include "controle_web.hpp"

#include <WebServer.h>
#include <WiFi.h>



ControleWeb::ControleWeb(const char *ssid, const char *password)
{
    WiFi.mode(WIFI_AP);

    if (WiFi.softAP(ssid, password))
    {
        Serial.printf("Rede Wi-Fi criada: %s\n", ssid);
        Serial.print("IP: ");
        Serial.println(WiFi.softAPIP());
    }
    else
    {
        Serial.println("Falha ao criar a rede Wi-Fi.");
    }
}
