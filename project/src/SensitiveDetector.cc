#include <SensitiveDetector.hh>

SensitiveDetector::SensitiveDetector(const G4String& name)
	: G4VSensitiveDetector(name),
	fTotalEnergyDeposit(0.),
	fOpticalPhotonCount(0.),
	fPrimaryParticleName("none") //для улучшения кода можно в конструкторе сразу задать нулевые параметры
{}

SensitiveDetector::~SensitiveDetector() {}

//Вызывается в начале каждого события (Event)
void SensitiveDetector::Initialize(G4HCofThisEvent*)
{
	fTotalEnergyDeposit = 0.;
	fOpticalPhotonCount = 0;
	fPrimaryParticleName = "missed";
}

G4bool SensitiveDetector::ProcessHits(G4Step* step, G4TouchableHistory*)
{
	G4Track* track = step->GetTrack();

	if (track->GetTrackID() == 1 && fPrimaryParticleName == "missed") // проверка на то, что частица первая в событии (TrackID начинается с 1)
	{
		fPrimaryParticleName = track->GetDefinition()->GetParticleName();
	}

	if (track->GetDefinition() == G4OpticalPhoton::OpticalPhotonDefinition()) // если фотон - считаем его 
	{
		if (track->GetCurrentStepNumber() == 1)
		{
			fOpticalPhotonCount++;
		}
		return false;
	}

	G4double edep = step->GetTotalEnergyDeposit(); // здесь смотрим энергию за шаг
	if (edep > 0)
	{
		fTotalEnergyDeposit += edep; 
	}

	return true;
}

void SensitiveDetector::EndOfEvent(G4HCofThisEvent*)
{
	G4int eventID = G4EventManager::GetEventManager()->GetConstCurrentEvent()->GetEventID();

	// выводим в консоль
	G4cout << "=== Event #" << eventID << " ==="
		<< " | Particle: " << fPrimaryParticleName
		<< " | E_dep: " << fTotalEnergyDeposit / MeV << " MeV"
		<< " | Scint. photons: " << fOpticalPhotonCount
		<< G4endl;

}

