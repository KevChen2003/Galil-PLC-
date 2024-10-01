#include "Galil.h"

int main(void) {

	
	EmbeddedFunctions funcs(true); // for simulator
	//Galil myGalil = Galil(&funcs, "192.168.0.120 -d");
	Galil myGalil(&funcs, "192.168.0.120 -d");

	uint16_t value = 0xFF00;
	myGalil.DigitalOutput(value);

	return 0;
}