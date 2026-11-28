#pragma once

#include <G4Event.hh>
#include <G4UserEventAction.hh>
#include <RunAction.hh>
#include <G4ParticleDefinition.hh>

class EventAction : public G4UserEventAction
{
public:
	EventAction(RunAction* runAction);
	~EventAction() override;

	void BeginOfEventAction(const G4Event* event) override;
	void EndOfEventAction(const G4Event* event) override;

	// Накопители одного события
	G4double fEdepScint;
	G4double fEdepLead;
	G4int fOpticalPhotons;

	G4int fSecCount; // всё вторичные частицы, кроме сцинтилляционных гамм
	G4int fCountIoni; // выбитые электроны (дельта-электроны)
	G4int fCountBrem; // гаммы тормозного излучения
	G4int fCountConv; // электрон позитронные пары

	G4bool fPrimaryEntered;
	G4double fEntryEnergy;
	G4String fStopVolume;

private:
	RunAction* fRunAction;
};