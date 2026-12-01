#include "EventAction.hh"
#include "RunAction.hh"

EventAction::EventAction(RunAction* runAction)
    : fRunAction(runAction)
{
}

void EventAction::BeginOfEventAction(const G4Event*)
{
    fEdepWater = 0.;
}

void EventAction::EndOfEventAction(const G4Event* event)
{
    fRunAction->AddEdep(fEdepWater);

    auto* man = G4AnalysisManager::Instance();
    man->FillNtupleIColumn(0, event->GetEventID());
    man->FillNtupleDColumn(1, fEdepWater / MeV);
    man->FillNtupleDColumn(2, fStopPos.x() / mm);
    man->FillNtupleDColumn(3, fStopPos.y() / mm);
    man->FillNtupleDColumn(4, fStopPos.z() / mm);
    man->AddNtupleRow();
}