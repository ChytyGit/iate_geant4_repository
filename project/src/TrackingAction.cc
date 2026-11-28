#include <TrackingAction.hh>

TrackingAction::TrackingAction(EventAction* eventAction)
	: fEventAction(eventAction)
{}

TrackingAction::~TrackingAction() {}

void TrackingAction::PreUserTrackingAction(const G4Track* track)
{
	// Учитываем только вторичные частицы
	if (track->GetParentID() == 0) return;

	// Оптические фотоны считаем отдельно и не включаем в общий счётчик вторичных
	if (track->GetDefinition() == G4OpticalPhoton::OpticalPhotonDefinition())
	{
		fEventAction->fOpticalPhotons++;
		return;
	}

	fEventAction->fSecCount++;

	const G4VProcess* creator = track->GetCreatorProcess();
	if (creator != nullptr)
	{
		G4String procName = creator->GetProcessName();
		if (procName == "eIoni" || procName == "muIoni")       fEventAction->fCountIoni++;
		else if (procName == "eBrem" || procName == "muBrems") fEventAction->fCountBrem++;
		else if (procName == "conv")                           fEventAction->fCountConv++;
	}
}

void TrackingAction::PostUserTrackingAction(const G4Track* track)
{
	// Отслеживаем финальную судьбу первичной частицы
	if (track->GetTrackID() != 1) return;

	const G4Step* lastStep = track->GetStep();
	if (lastStep == nullptr) return;

	const G4StepPoint* postPoint = lastStep->GetPostStepPoint();
	if (postPoint->GetStepStatus() == fWorldBoundary)
	{
		fEventAction->fStopVolume = "escaped";
	}
	else
	{
		const G4VPhysicalVolume* stopVol = lastStep->GetPreStepPoint()->GetTouchableHandle()->GetVolume();
		if (stopVol != nullptr)
		{
			fEventAction->fStopVolume = stopVol->GetName();
		}
	}
}