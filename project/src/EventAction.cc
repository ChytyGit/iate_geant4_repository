#include <EventAction.hh>

EventAction::EventAction(RunAction* runAction)
	: fEdepScint(0.), fEdepLead(0.), fOpticalPhotons(0),
	fSecCount(0), fCountIoni(0), fCountBrem(0), fCountConv(0),
	fPrimaryEntered(false), fEntryEnergy(0.), fStopVolume("escaped"),
	fRunAction(runAction)
{}

EventAction::~EventAction() {}

void EventAction::BeginOfEventAction(const G4Event*)
{
	fEdepScint = 0.;
	fEdepLead = 0.;
	fOpticalPhotons = 0;

	fSecCount = 0;
	fCountIoni = 0;
	fCountBrem = 0;
	fCountConv = 0;

	fPrimaryEntered = false;
	fEntryEnergy = 0.;
	fStopVolume = "escaped";
}

void EventAction::EndOfEventAction(const G4Event* event)
{
	// Читаем параметры первичной частицы (доступны даже при промахе)
	G4String primaryName = "unknown";
	G4double initEnergy = 0.;

	if (event->GetNumberOfPrimaryVertex() > 0)
	{
		const G4PrimaryVertex* vertex = event->GetPrimaryVertex(0);
		if (vertex->GetNumberOfParticle() > 0)
		{
			const G4PrimaryParticle* primary = vertex->GetPrimary(0);
			primaryName = primary->GetParticleDefinition()->GetParticleName();
			initEnergy = primary->GetKineticEnergy();
		}
	}

	// Передаём итоги события в RunAction
	if (primaryName == "mu-")
	{
		fRunAction->fMuGen++;
		if (fEdepScint > 0.) fRunAction->fMuDet++;
		fRunAction->fMuEdepLead += fEdepLead;
		fRunAction->fMuEdepScint += fEdepScint;
	}
	else if (primaryName == "e-")
	{
		fRunAction->fElGen++;
		if (fEdepScint > 0.) fRunAction->fElDet++;
		fRunAction->fElEdepLead += fEdepLead;
		fRunAction->fElEdepScint += fEdepScint;
	}

	fRunAction->fTotalSec += fSecCount;
	fRunAction->fTotalIoni += fCountIoni;
	fRunAction->fTotalBrem += fCountBrem;
	fRunAction->fTotalConv += fCountConv;

	// Выводим первые 5 событий для наглядности
	G4int eventID = event->GetEventID();
	if (eventID < 5)
	{
		G4cout << "Event #" << eventID
			<< " | " << primaryName << " (" << initEnergy / MeV << " MeV)"
			<< " | E_in: " << fEntryEnergy / MeV << " MeV"
			<< " | E_Pb: " << fEdepLead / MeV << " MeV"
			<< " | E_Scint: " << fEdepScint / MeV << " MeV"
			<< " | Phot: " << fOpticalPhotons
			<< " | Stop: " << fStopVolume
			<< G4endl;
	}
}