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

	myGalil.AnalogInputRange(0, 1);
	// myGalil.AnalogOutput(0, 0.5);
	std::cout << myGalil.AnalogInput(0) << '\n';

	// myGalil.WriteEncoder();

	// std::cout << myGalil.ReadEncoder() << '\n';

	/*
	myGalil.setSetPoint(5);

	std::cout << "Setpoint: " << myGalil.getSetPoint() << '\n';

	myGalil.setKp(1);
	myGalil.setKi(2);
	myGalil.setKd(3);

	std::cout << "Kp " << myGalil.getKp() << '\n';
	std::cout << "Ki " << myGalil.getKi() << '\n';
	std::cout << "Kd " << myGalil.getKd() << '\n';
	*/ 
	/*
	std::cout << myGalil;

	myGalil.setSetPoint(5);

	myGalil.setKp(1);
	myGalil.setKi(2);
	myGalil.setKd(3);


	Galil galil2 = myGalil;

	std::cout << galil2;

	std::cout << "Setpoint: " << galil2.getSetPoint() << '\n';
	std::cout << "Kp " << galil2.getKp() << '\n';
	std::cout << "Ki " << galil2.getKi() << '\n';
	std::cout << "Kd " << galil2.getKd() << '\n';
	*/

	/*
	myGalil.AnalogInput(0);
	Galil galil2 = myGalil;
	myGalil.PrintBuffer();
	galil2.PrintBuffer();
	*/

	return 0;
}