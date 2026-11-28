#include <SteppingAction.hh>

SteppingAction::SteppingAction(EventAction* eventAction)
	: fEventAction(eventAction)
{}

SteppingAction::~SteppingAction() {}

void SteppingAction::UserSteppingAction(const G4Step* step)
{
	// Объём, в котором совершён шаг и выделилась энергия — всегда PreStepPoint
	const G4VPhysicalVolume* prePhys = step->GetPreStepPoint()->GetTouchableHandle()->GetVolume();
	if (prePhys == nullptr) return;

	G4String volName = prePhys->GetLogicalVolume()->GetName();
	G4double edep = step->GetTotalEnergyDeposit();

	if (edep > 0.)
	{
		if (volName == "scintLogical")      fEventAction->fEdepScint += edep;
		else if (volName == "leadLogical")  fEventAction->fEdepLead += edep;
	}

	// Вход первичной частицы в сцинтиллятор через границу — проверяем PostStepPoint
	const G4Track* track = step->GetTrack();
	const G4StepPoint* postPoint = step->GetPostStepPoint();

	if (track->GetTrackID() == 1 && postPoint->GetStepStatus() == fGeomBoundary)
	{
		const G4VPhysicalVolume* nextPhys = postPoint->GetTouchableHandle()->GetVolume();
		if (nextPhys != nullptr && nextPhys->GetLogicalVolume()->GetName() == "scintLogical")
		{
			if (!fEventAction->fPrimaryEntered)
			{
				fEventAction->fPrimaryEntered = true;
				fEventAction->fEntryEnergy = postPoint->GetKineticEnergy();
			}
		}
	}
}