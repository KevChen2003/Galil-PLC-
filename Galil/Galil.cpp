#include "Galil.h"

Galil::Galil() {
	Functions = new EmbeddedFunctions();
	Functions->GOpen(defaultAddress.c_str(), &g);

	ControlParameters[0] = 1.0;
	ControlParameters[1] = 0.0;
	ControlParameters[2] = 0.0;
	setPoint = 0;
}

Galil::Galil(EmbeddedFunctions* Funcs, GCStringIn address) : Galil() {
	this->Functions = Funcs; 
	this->defaultAddress = address;
	Functions->GOpen(defaultAddress.c_str(), &g);
}

Galil::Galil(const Galil& other) {
	Functions = new EmbeddedFunctions(*other.Functions);
	std::string defaultAddress = other.defaultAddress;
	setPoint = other.setPoint;
	std::copy(std::begin(other.ControlParameters), std::end(other.ControlParameters), std::begin(this->ControlParameters));
	Functions->GOpen(defaultAddress.c_str(), &g);
}

Galil::~Galil() {
	Functions->GClose(g);
	delete Functions;
}

