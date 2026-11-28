#include <RunAction.hh>

RunAction::RunAction() : fMuGen(0), fMuDet(0), fMuEdepLead(0.), fMuEdepScint(0.),
fElGen(0), fElDet(0), fElEdepLead(0.), fElEdepScint(0.),
fTotalSec(0), fTotalIoni(0), fTotalBrem(0), fTotalConv(0)
{}

RunAction::~RunAction() {};

void RunAction::BeginOfRunAction(const G4Run* run)
{
	fMuGen = 0; fMuDet = 0; fMuEdepLead = 0.; fMuEdepScint = 0.;
	fElGen = 0; fElDet = 0; fElEdepLead = 0.; fElEdepScint = 0.;
	fTotalSec = 0; fTotalIoni = 0; fTotalBrem = 0; fTotalConv = 0;

	G4cout << "\n>>> Start Run #" << run->GetRunID()
		<< " (events: " << run->GetNumberOfEventToBeProcessed() << ")"
		<< G4endl;
}

void RunAction::EndOfRunAction(const G4Run* run)
{
	G4int totalEvents = run->GetNumberOfEvent();
	if (totalEvents == 0) return;

	G4cout << "\n=== Run #" << run->GetRunID()
		<< " Summary (" << totalEvents << " events) ===" << G4endl;

	if (fMuGen > 0)
	{
		G4double muEff = 100. * fMuDet / fMuGen;
		G4double muMeanPb = fMuEdepLead / fMuGen;
		G4double muMeanSc = (fMuDet > 0) ? (fMuEdepScint / fMuDet) : 0.;

		G4cout << "mu- : " << fMuDet << "/" << fMuGen << " (" << muEff << "%)"
			<< " | <E_Pb>: " << muMeanPb / MeV << " MeV"
			<< " | <E_Scint>: " << muMeanSc / MeV << " MeV" << G4endl;
	}

	if (fElGen > 0)
	{
		G4double elEff = 100. * fElDet / fElGen;
		G4double elMeanPb = fElEdepLead / fElGen;
		G4double elMeanSc = (fElDet > 0) ? (fElEdepScint / fElDet) : 0.;

		G4cout << "e-  : " << fElDet << "/" << fElGen << " (" << elEff << "%)"
			<< " | <E_Pb>: " << elMeanPb / MeV << " MeV"
			<< " | <E_Scint>: " << elMeanSc / MeV << " MeV" << G4endl;
	}

	G4cout << "Secondaries: " << fTotalSec
		<< " (Ioni: " << fTotalIoni
		<< ", Brem: " << fTotalBrem
		<< ", conv: " << fTotalConv << ")" << G4endl;
	G4cout << "==========================================\n" << G4endl;
}