#include "PrimaryGenerator.hh"

#include <G4ParticleGun.hh>
#include <G4Proton.hh>
#include <G4Event.hh>
#include <G4SystemOfUnits.hh>

PrimaryGenerator::PrimaryGenerator()
{
    fParticleGun = new G4ParticleGun(1);
}

PrimaryGenerator::~PrimaryGenerator()
{
    delete fParticleGun;
}

void PrimaryGenerator::GeneratePrimaries(G4Event* anEvent)
{
    fParticleGun->SetParticleDefinition(G4Proton::ProtonDefinition());
    fParticleGun->SetParticleEnergy(150. * MeV);
    fParticleGun->SetParticlePosition(G4ThreeVector(0., 0., -5. * cm));
    fParticleGun->SetParticleMomentumDirection(G4ThreeVector(0., 0., 1.));
    fParticleGun->GeneratePrimaryVertex(anEvent);
}