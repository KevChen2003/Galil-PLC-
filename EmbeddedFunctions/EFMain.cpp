#include <msclr/marshal_cppstd.h>
#include <iostream>
#include "EmbeddedFunctions.h"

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

	return 0;
}