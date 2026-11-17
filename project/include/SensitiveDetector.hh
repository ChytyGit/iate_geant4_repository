#pragma once

#include <G4VSensitiveDetector.hh>
#include <G4Step.hh>
#include <G4Track.hh>
#include <G4Event.hh>
#include <G4EventManager.hh>
#include <G4HCofThisEvent.hh>
#include <G4SystemOfUnits.hh>
#include <G4OpticalPhoton.hh>

class SensitiveDetector : public G4VSensitiveDetector
{
public:
	SensitiveDetector(const G4String& name);
	~SensitiveDetector() override;

	void Initialize(G4HCofThisEvent*) override;
	G4bool ProcessHits(G4Step* step, G4TouchableHistory*) override;
	void EndOfEvent(G4HCofThisEvent*) override;

private:
	G4double fTotalEnergyDeposit;
	G4int fOpticalPhotonCount;
	G4String fPrimaryParticleName;
};