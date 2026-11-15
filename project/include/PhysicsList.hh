#include <G4VModularPhysicsList.hh>
#include <G4OpticalPhysics.hh>
#include <G4EmStandardPhysics.hh>

class ModularPhysics : public G4VModularPhysicsList
{
public:
	ModularPhysics();
	~ModularPhysics();
};