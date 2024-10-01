#include "Galil.h"

int main(void) {

	
	EmbeddedFunctions funcs(true); // for simulator
	//Galil myGalil = Galil(&funcs, "192.168.0.120 -d");
	Galil myGalil(&funcs, "192.168.0.120 -d");

	myGalil.DigitalOutput(3);

	return 0;
}