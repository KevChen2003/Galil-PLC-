#include "Galil.h"

Galil::Galil() {
	Functions = new EmbeddedFunctions();
	response = Functions->GOpen(defaultAddress.c_str(), &g);

	ControlParameters[0] = 1.0;
	ControlParameters[1] = 0.0;
	ControlParameters[2] = 0.0;
	setPoint = 0;
}

Galil::Galil(EmbeddedFunctions* Funcs, GCStringIn address) : Galil() {
	this->Functions = Funcs; 
	this->defaultAddress = address;
	response = Functions->GOpen(defaultAddress.c_str(), &g);
}

Galil::Galil(const Galil& other) {
	Functions = new EmbeddedFunctions(*other.Functions);
	std::string defaultAddress = other.defaultAddress;
	setPoint = other.setPoint;
	std::copy(std::begin(other.ControlParameters), std::end(other.ControlParameters), std::begin(this->ControlParameters));
	response = Functions->GOpen(defaultAddress.c_str(), &g);
}

Galil::~Galil() {
	response = Functions->GClose(g);
	// delete Functions;
}

void Galil::DigitalOutput(uint16_t value) {
	uint8_t low_bytes = value & 0x00FF;
	uint8_t high_bytes = (value >> 8) & 0xFF;

	std::string command = "OP " + std::to_string(low_bytes) + "," + std::to_string(high_bytes) + ";";
	response = Functions->GCommand(g, command.c_str(), buffer, buffer_len, &num_bytes);
	if (response != G_NO_ERROR) {
		throw std::runtime_error("Error setting digital output");
	}
}

void Galil::DigitalByteOutput(bool bank, uint8_t value) {
	std::string command;
	if (bank == 0) {
		// low bits
		command = "OP " + std::to_string(value) + ";";
	}
	else {
		// high bits
		int lowbank = DigitalByteInput(0);
		command = "OP " + std::to_string(lowbank) + "," + std::to_string(value) + ";";
	}
	response = Functions->GCommand(g, command.c_str(), buffer, buffer_len, &num_bytes);
	if (response != G_NO_ERROR) {
		throw std::runtime_error("Error setting digital byte output");
	}
}

uint16_t Galil::DigitalInput() {
	std::string value = "";
	for (int i = 0; i <= 15; i++) {
		int val = DigitalBitInput(i);
		// storing in reverse since LEDs are arranged from least to most significant bits
		if (val == 1) {
			value = "1" + value;
		}
		else {
			value = "0" + value;
		}
	}
	return std::stoi(value, nullptr, 2);
}

void Galil::DigitalBitOutput(bool val, uint8_t bit) {
	uint16_t bitOutput = DigitalInput();

	if (bit > 15) {
		throw std::runtime_error("Bit value must be between 0-15");
	}

	if (val == 1) {
		// set the bit to 1 using OR operation
		bitOutput |= (1 << bit);
	}
	else {
		// set the bit to 0 using AND operation, (1 << bit) creates a 1 bit mask like 00100
		// negating it creates the reverse, 11011, allowing you to set that one bit to 0, and the rest
		// are kept to their original
		bitOutput &= ~(1 << bit);
	}
	DigitalOutput(bitOutput);
}

uint8_t Galil::DigitalByteInput(bool bank) {
	std::string value = "";
	if (bank == 0) {
		// low bank
		for (int i = 0; i <= 7; i++) {
			int val = DigitalBitInput(i);
			// storing in reverse since LEDs are arranged from least to most significant bits
			if (val == 1) {
				value = "1" + value;
			}
			else {
				value = "0" + value;
			}
		}
	}
	else {
		for (int i = 8; i <= 15; i++) {
			int val = DigitalBitInput(i);
			// storing in reverse since LEDs are arranged from least to most significant bits
			if (val == 1) {
				value = "1" + value;
			}
			else {
				value = "0" + value;
			}
		}
	}
	return std::stoi(value, nullptr, 2);
}

bool Galil::DigitalBitInput(uint8_t bit) {
	std::string command = "MG @IN[" + std::to_string(bit) + "]; ";
	response = Functions->GCommand(g, command.c_str(), buffer, buffer_len, &num_bytes);
	if (response == G_NO_ERROR) {

		int start;

		std::string buffer_str;
		buffer_str = buffer;

		if (buffer_str[0] == ' ') {
			start = 1;
		}
		else {
			start = 0;
		}

		if (start == 1) {
			std::string val = buffer_str.substr(start, buffer_str.find('.') - 1);
			if (val == "1") {
				return 1;
			}
			else {
				return 0;
			}
		}
		else {
			if (buffer[0] == '1') {
				return 1;
			}
			else {
				return 0;
			}
		}
	}
	else {
		throw std::runtime_error("Error reading digital input.");
	}
}

void Galil::SendUnsuccessfulCommand() {
	response = Functions->GCommand(g, "abcde;", buffer, buffer_len, &num_bytes);
}

bool Galil::CheckSuccessfulWrite() {
	// buffer stores last response, if it has a '?', then it was an invalid command
	// When the command is acceptable it gives you \n (from forums)
	if (response != G_NO_ERROR) {
		return 0;
	}
	/* code for checking if buffer has '\n' == success
	for (int i = 0; i < num_bytes; i++) {
		if (buffer[i] == '\n') {
			return 1;
		}
	}
	return 0;
	*/
	for (int i = 0; i < num_bytes; i++) {
		if (buffer[i] == '?') {
			return 0;
		}
	}
	return 1;
}

float Galil::AnalogInput(uint8_t channel) {
	
	std::string command = "MG @AN[" + std::to_string(channel) + "];";
	response = Functions->GCommand(g, command.c_str(), buffer, buffer_len, &num_bytes);
	if (response == G_NO_ERROR) {
		std::string buffer_str = buffer;
		std::string val = buffer_str.substr(0, buffer_str.find('\n'));
		return std::stof(val);
	}
}

void Galil::AnalogOutput(uint8_t channel, double voltage) {
	// round voltage to 2dp
	voltage = round(voltage * 100.0) / 100.0;
	std::string command = "AO " + std::to_string(channel) + "," + std::to_string(voltage) + ";";
	response = Functions->GCommand(g, command.c_str(), buffer, buffer_len, &num_bytes);
	if (response != G_NO_ERROR) {
		throw std::runtime_error("Error setting analog output.");
	}
}

void Galil::AnalogInputRange(uint8_t channel, uint8_t range) {
	std::string command = "AQ " + std::to_string(channel) + "," + std::to_string(range) + ";";
	response = Functions->GCommand(g, command.c_str(), buffer, buffer_len, &num_bytes);
	if (response != G_NO_ERROR) {
		throw std::runtime_error("Error setting input range.");
	}
}

void Galil::WriteEncoder() {
	response = Functions->GCommand(g, "WE 0;", buffer, buffer_len, &num_bytes);
	if (response != G_NO_ERROR) {
		throw std::runtime_error("Error writing to encoder.");
	}
}

int Galil::ReadEncoder() {
	response = Functions->GCommand(g, "QE 0;", buffer, buffer_len, &num_bytes);
	if (response == G_NO_ERROR) {
		std::string buffer_str = buffer;
		std::string val = buffer_str.substr(0, buffer_str.find('\n'));
		return std::stoi(val);
	}
	else {
		throw std::runtime_error("Error reading from encoder.");
	}
}

void Galil::setSetPoint(int s) {
	setPoint = s;
}

double Galil::getSetPoint() {
	return setPoint;
}

void Galil::setKp(double gain) {
	ControlParameters[0] = gain;
}

double Galil::getKp() {
	return ControlParameters[0];
}

void Galil::setKi(double gain) {
	ControlParameters[1] = gain;
}

double Galil::getKi() {
	return ControlParameters[1];
}

void Galil::setKd(double gain) {
	ControlParameters[2] = gain;
}

double Galil::getKd() {
	return ControlParameters[2];
}

std::ostream& operator<<(std::ostream& output, Galil& galil) {
	char info[2048];
	int info_len = sizeof(info);
	galil.response = galil.Functions->GInfo(galil.g, info, info_len);

	if (galil.response == G_NO_ERROR) {
		output << "GInfo: " << info << "\n\n";
	}
	else {
		std::runtime_error("Error retrieving GInfo.");
	}

	char version[2048];
	int version_len = sizeof(version);

	galil.response = galil.Functions->GVersion(version, version_len);

	if (galil.response == G_NO_ERROR) {
		output << "GVersion: " << version << "\n\n";
	}
	else {
		std::runtime_error("Error retriving GVersion.");
	}
	return output;
}

Galil& Galil::operator=(const Galil& other) {
	if (this == &other) {
		// self assignment
		return *this;
	}

	Functions = new EmbeddedFunctions(*other.Functions);
	std::string defaultAddress = other.defaultAddress;
	setPoint = other.setPoint;
	std::copy(std::begin(other.ControlParameters), std::end(other.ControlParameters), std::begin(this->ControlParameters));
	response = Functions->GOpen(defaultAddress.c_str(), &g);

	return *this;
}

void Galil::PrintBuffer() {
	std::cout << "Buffer: " << buffer << '\n';
}