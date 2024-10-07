#include "EmbeddedFunctions.h"
#include <iostream>
#using <System.dll>
using namespace System; 
using namespace System::Net::Sockets;
using namespace System::IO;

// assume don't need to write constructor since nothing needs to be initialized in it

EmbeddedFunctions::~EmbeddedFunctions() {
	this->GClose();
}

void EmbeddedFunctions::GOpen(String^ address, const int port) {
	try {
		Client = gcnew TcpClient();
		Client->Connect(address, port);
		Client->SendBufferSize = 64;
		Client->ReceiveBufferSize = 2048; 
		Client->SendTimeout = 500;
		Client->ReceiveTimeout = 500;
		Client->NoDelay = true;
		Stream = Client->GetStream();
		std::cout << "Connected to Galil Controller" << '\n';
	}
	catch (SocketException^ e) {
		std::cerr << "Socket Exception: " << '\n';
		throw gcnew Exception("Socket Exception error when connecting to Galil Controller.");
	}
}

void EmbeddedFunctions::GClose() {
	if (Stream != nullptr) {
		Stream->Close();
	}
	if (Client != nullptr) {
		Client->Close();
	}
	std::cout << "Connection closed" << '\n';
}

