#using <System.dll>
#include <msclr/marshal_cppstd.h>
#include <iostream>
#include "EmbeddedFunctions.h"

using namespace System; 
using namespace System::Net::Sockets;
using namespace System::IO;

// assume don't need to write constructor since nothing needs to be initialized in it
EmbeddedFunctions::EmbeddedFunctions() {
}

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
		// converting String^ to std::string so that it can be output
		std::string ErrorMessage = msclr::interop::marshal_as<std::string>(e->Message);
		std::cerr << "Socket Exception: " << ErrorMessage << '\n';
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

String^ EmbeddedFunctions::GCommand(String^ command) { 
	if (Client == nullptr || Stream == nullptr) {
		throw gcnew Exception("No active connection to Galil Controller.");
	}

	try {
		if (!command->EndsWith(";")) {
			command += ";";
		}
		array<uint8_t>^ SendData = gcnew array<uint8_t>(64);
		array<uint8_t>^ RecvData = gcnew array<uint8_t>(2048);
		SendData = System::Text::Encoding::ASCII->GetBytes(command);
		Stream->Write(SendData, 0, SendData->Length);
		Threading::Thread::Sleep(10);
		Stream->Read(RecvData, 0, RecvData->Length);
		String^ Response = System::Text::Encoding::ASCII->GetString(RecvData);

		// honestly probably not needed, seems like the exception is already caught
		for (int i = 0; i < Response->Length; i++) {
			if (Response[i] == '?') {
				throw gcnew Exception("Unknown Command.");
			}
		}
		return Response;
	}
	catch (Exception^ e) {
		std::string ErrorMessage = msclr::interop::marshal_as<std::string>(e->Message);
		std::cerr << "Exception found when sending command: " << ErrorMessage << '\n';
		throw gcnew Exception("Failed to send command to Galil Controller.");
	}
}