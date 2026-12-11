#include "controle_web.hpp"

#include <Arduino.h>
#include <LittleFS.h>
#include <WebServer.h>
#include <WiFi.h>


ControleWeb::ControleWeb(const char *ssid, const char *password)
    : ssid(ssid), password(password), server(80)
{
    WiFi.mode(WIFI_AP);

    if (WiFi.softAP(this->ssid, this->password))
    {
        Serial.printf("Rede Wi-Fi criada: %s\n", this->ssid);
        Serial.print("IP: ");
        Serial.println(WiFi.softAPIP());
    }
    else
    {
        Serial.println("Falha ao criar a rede Wi-Fi.");
    }
}

void ControleWeb::begin()
{
    filesystemReady = LittleFS.begin(true);
    if (!filesystemReady)
    {
        Serial.println("Falha ao iniciar LittleFS.");
    }

    paginaWeb();
    server.begin();
    Serial.println("Servidor web iniciado.");
}

void ControleWeb::paginaWeb()
{
    server.on("/", HTTP_GET, [this]() {
        if (!filesystemReady)
        {
            server.send(500, "text/plain", "LittleFS indisponivel");
            return;
        }

        File page = LittleFS.open("/index.html", "r");
        if (!page)
        {
            server.send(404, "text/plain", "index.html nao encontrado");
            return;
        }

        server.streamFile(page, "text/html");
        page.close();
    });

    server.on("/api/joystick", HTTP_POST, [this]() {
        if (!server.hasArg("direction"))
        {
            server.send(400, "text/plain", "Parametro direction ausente");
            return;
        }

        const String direction = server.arg("direction");
        if (direction != "forward" && direction != "left" &&
            direction != "backward" && direction != "right" && direction != "stop")
        {
            server.send(400, "text/plain", "Direcao invalida");
            return;
        }

        joystickCommand = direction;
        Serial.printf("Comando do joystick: %s\n", joystickCommand.c_str());
        server.send(200, "application/json", "{\"ok\":true}");
    });

    server.on("/api/led", HTTP_POST, [this]() {
        ledState = !ledState;
        server.send(200, "application/json", ledState ? "{\"state\":\"on\"}" : "{\"state\":\"off\"}");
    });
}

void ControleWeb::handleClient()
{
    server.handleClient();
}
