#include "EmbeddedFunctions.h"
#include <msclr/marshal_cppstd.h>
#include <iostream>

int main(void) {

	EmbeddedFunctions^ EF = gcnew EmbeddedFunctions();
	//String^ address = "192.168.0.120"; // physical galil
	String^ address = "127.0.0.1"; // simulator
	int port = 26000;
	EF->GOpen(address, port);
	String^ Response = EF->GCommand("OP 1,0;");
	std::string StrResponse = msclr::interop::marshal_as<std::string>(Response);
	std::cout << "Response: " << StrResponse << '\n';

	EF->GClose();
	std::cout << "Connection closed successfully." << '\n';

	return 0;
}