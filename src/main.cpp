#include <Arduino.h>
#include "giroflex.hpp"
#include "controle_web.hpp"


bool giroflexState = false;
Giroflex giroflex;

bool controleWebState = true;
ControleWeb *controleWeb = nullptr;

// Executa ao iniciar o programa
void setup() {
	Serial.begin(115200);
	Serial.println("Olá, mundo!");
	
	if (giroflexState) giroflex.setupGiroflex(2, 26);
	if (controleWebState) {
		controleWeb = new ControleWeb("DHDC-ESP32", "dhdc-esp32");
		controleWeb->begin();
	}
}



// Executa em loop
void loop() {
	if (controleWeb != nullptr) controleWeb->handleClient();
	if (giroflexState) giroflex.voidGiroflex();
}