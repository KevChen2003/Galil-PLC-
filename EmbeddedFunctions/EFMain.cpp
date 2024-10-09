/*
#using <System.dll>
#include <msclr/marshal_cppstd.h>
#include <iostream>
#include "EmbeddedFunctions.h"

using namespace System;

int main(void) {
	
	EmbeddedFunctions^ EF = gcnew EmbeddedFunctions();
	//String^ address = "192.168.0.120"; // physical galil
	String^ address = "127.0.0.1"; // simulator
	int port = 26000;
	EF->GOpen(address, port);
	//String^ Response = EF->GCommand("AO 0,2.5");
	String^ Response = EF->GCommand("abcde");
	std::string StrResponse = msclr::interop::marshal_as<std::string>(Response);
	std::cout << "Response: " << StrResponse << '\n';

	EF->GClose();
	std::cout << "Connection closed successfully." << '\n';
	

	// KeyAvailable will just return true if there is a Key in the input stream. Input stream is all the keys that have been pressed since the program's beginning
	// and ReadKey will remove 1 by 1

	
	ConsoleKeyInfo key;

	while (key.Key != ConsoleKey::Escape) {
		key = Console::ReadKey(); // this is a blockign function, will halt all executions nad wait here
		Console::WriteLine(key.Key.ToString());
	}
	

	while (true) {
		int i = 0;
		if (Console::KeyAvailable) {
			std::cout << i << '\n';
			i++;
		}
	}

	return 0;
}
*/

#include "EmbeddedFunctions.h"

int main(void) {
	EmbeddedFunctions^ ef = gcnew EmbeddedFunctions();
	ef->GOpen("192.168.0.120", 26000);
	Threading::Thread::Sleep(50);

	String^ Response;

	// Check sending a command
	Console::WriteLine("Sending command: OP 255, 255;");
	Response = ef->GCommand("OP 255, 255;");
	Console::WriteLine("Response: " + Response);

	// Check receiving a response
	Threading::Thread::Sleep(50);
	Console::WriteLine("Sending command: TI 0;");
	Response = ef->GCommand("TI 0;");
	Console::WriteLine("Response should be 255: " + Response);

	Console::WriteLine("Press any key to continue...");
	Console::ReadKey();

	// Set the analog output to 3.0V, without the semicolon (they should check for this)
	ef->GCommand("AO 0, 3.0");
	Threading::Thread::Sleep(1000);
	ef->GCommand("AO 0, 0.0");
	// Read the AI0 voltage (potentiometer) and print it to the console until a key is pressed
	while (!Console::KeyAvailable) {
		Response = ef->GCommand("MG @AN[0];");
		// double Voltage = Convert::ToDouble(Response->Substring(0, Response->Length - 2));
		Console::WriteLine("Voltage:" + Response);
		Threading::Thread::Sleep(100);
	}

	ef->GClose();
	Console::WriteLine("Press any key to continue...");
	Console::ReadKey();

	return 0;
}