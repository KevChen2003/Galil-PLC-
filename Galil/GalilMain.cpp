#using <System.dll>
#include "Galil.h"

using namespace System;

int main(void) {
	
	// EmbeddedFunctions funcs; // for real Galil
	EmbeddedFunctions funcs(true); // for simulator
	//Galil myGalil = Galil(&funcs, "192.168.0.120 -d");
	Galil myGalil(&funcs, "192.168.0.120 -d");

	// myGalil.DigitalOutput(0xFFFF);
	
	myGalil.DigitalByteOutput(0, 255); 

	// std::cout << myGalil.DigitalInput() << '\n';
	
	// myGalil.DigitalBitOutput(0,4);
	
	std::cout << myGalil.DigitalInput() << '\n';
	
	std::cout << myGalil.DigitalBitInput(4) << '\n';

	int val = myGalil.DigitalByteInput(0);
	std::cout << val << '\n';

	int val2 = myGalil.DigitalByteInput(1);
	std::cout << val2 << '\n';
	
	std::cout << myGalil;

	// myGalil.SendUnsuccessfulCommand();
	
	std::cout << myGalil.CheckSuccessfulWrite() << '\n';

	myGalil.AnalogInputRange(0, 2);
	myGalil.AnalogOutput(0, 0.0);
	std::cout << myGalil.AnalogInput(0) << '\n';

	// myGalil.WriteEncoder();
	
	std::cout << myGalil.ReadEncoder() << '\n';
	
	/*
	ConsoleKeyInfo key;

	while (key.Key != ConsoleKey::Escape) {
		key = Console::ReadKey();
		if (key.Key == ConsoleKey::B) {
			std::cout << "Pressed B" << '\n';
		}
		else if (key.Key == ConsoleKey::DownArrow) {
			myGalil.WriteEncoder();
		}
	}
	*/
	
	myGalil.setSetPoint(5);

	std::cout << "Setpoint: " << myGalil.getSetPoint() << '\n';

	myGalil.setKp(1);
	myGalil.setKi(2);
	myGalil.setKd(3);

	std::cout << "Kp " << myGalil.getKp() << '\n';
	std::cout << "Ki " << myGalil.getKi() << '\n';
	std::cout << "Kd " << myGalil.getKd() << '\n';
	
	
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
	
	/*
	myGalil.AnalogInput(0);
	Galil galil2 = myGalil;
	myGalil.PrintBuffer();
	galil2.PrintBuffer();
	*/
	/*
	EmbeddedFunctions funcs; // for real Galil
	Galil myGalil(&funcs, "192.168.0.120 -d");

	myGalil.DigitalOutput(0); // turn off all digital outputs

	myGalil.AnalogOutput(0, 0); // turn off analog motor channel == set motor to 0V

	myGalil.AnalogInputRange(0, 1);

	ConsoleKeyInfo key;

	std::string numStr = "";

	int num1 = 0;

	while (key.Key != ConsoleKey::Enter) {
		key = Console::ReadKey();
		if (key.Key == ConsoleKey::D1) {
			numStr = "1" + numStr;
			num1++;
		}
		else if (key.Key == ConsoleKey::D0) {
			numStr = "0" + numStr;
		}
	}

	if (numStr == "0000000000000000") {
		// assuming 16 0's in question
		return 0;
	}

	int val = std::stoi(numStr, nullptr, 2);

	std::cout << "Read: " << val << '\n';

	myGalil.DigitalOutput(std::stoi(numStr, nullptr, 2));

	float v = myGalil.AnalogInput(0);

	float m = (v + num1) / 2;

	myGalil.DigitalOutput(m);
	*/
	return 0;
}