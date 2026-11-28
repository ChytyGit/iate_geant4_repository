#pragma once\

#include <G4Run.hh>
#include <G4UserRunAction.hh>
#include <globals.hh>
#include <G4SystemOfUnits.hh>

class RunAction : public G4UserRunAction
{
public:
	RunAction();
	~RunAction() override;

	void BeginOfRunAction(const G4Run* run) override;
	void EndOfRunAction(const G4Run* run) override;

	// Счётчики по мюонам
	G4int fMuGen;
	G4int fMuDet;
	G4double fMuEdepLead;
	G4double fMuEdepScint;

	// Счётчики по электронам
	G4int fElGen;
	G4int fElDet;
	G4double fElEdepLead;
	G4double fElEdepScint;

	// Вторичные частицы по основным процессам
	G4int fTotalSec; // всё вторичные частицы, кроме сцинтилляционных гамм
	G4int fTotalIoni; // выбитые электроны (дельта-электроны)
	G4int fTotalBrem; // гаммы тормозного излучения
	G4int fTotalConv; // электрон позитронные пары
};
