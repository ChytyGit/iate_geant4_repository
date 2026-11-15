#include <PhysicsList.hh>

ModularPhysics::~ModularPhysics() {};

ModularPhysics::ModularPhysics()
{
	RegisterPhysics(new G4OpticalPhysics);
	RegisterPhysics(new G4EmStandardPhysics);
}