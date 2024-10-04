#include "Galil.h"

int main(void) {

	//EmbeddedFunctions funcs; // for real Galil
	EmbeddedFunctions funcs(true); // for simulator
	//Galil myGalil = Galil(&funcs, "192.168.0.120 -d");
	Galil myGalil(&funcs, "192.168.0.120 -d");

	// myGalil.DigitalOutput(0xF0F0);
	// myGalil.DigitalByteOutput(1, 255); 

	// myGalil.DigitalInput();

	// std::cout << myGalil.DigitalInput() << '\n';

	// std::cout << myGalil.DigitalBitInput(4) << '\n';

	// std::cout << myGalil.DigitalByteInput(1) << '\n';

	// myGalil.SendUnsuccessfulCommand();

	// std::cout << myGalil.CheckSuccessfulWrite() << '\n';

	//myGalil.AnalogInputRange(0, 1);
	myGalil.AnalogOutput(0, 2.5);
	//std::cout << myGalil.AnalogInput(0) << '\n';

	// myGalil.WriteEncoder();

	std::cout << myGalil.ReadEncoder() << '\n';

	return 0;
}