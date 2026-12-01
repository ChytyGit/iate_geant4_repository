// SteppingAction.cc
#include "SteppingAction.hh"
#include "EventAction.hh"

#include <G4Step.hh>
#include <G4Track.hh>
#include <G4AnalysisManager.hh>
#include <G4SystemOfUnits.hh>
#include <Randomize.hh>

SteppingAction::SteppingAction(EventAction* eventAction)
    : fEventAction(eventAction)
{
}

void SteppingAction::UserSteppingAction(const G4Step* step)
{
    auto* preVol = step->GetPreStepPoint()->GetTouchableHandle()->GetVolume();
    if (!preVol || preVol->GetLogicalVolume()->GetName() != "waterLogical") return;

    auto* man = G4AnalysisManager::Instance();
    G4double edep = step->GetTotalEnergyDeposit();

    if (edep > 0.) {
        G4double z1 = step->GetPreStepPoint()->GetPosition().z();
        G4double z2 = step->GetPostStepPoint()->GetPosition().z();
        G4double z = z1 + G4UniformRand() * (z2 - z1);

        man->FillH1(0, z / mm, edep / MeV);
        fEventAction->AddEdep(edep);
    }

    // Фиксируем точку остановки первичного протона внутри воды
    const G4Track* track = step->GetTrack();
    if (track->GetTrackID() == 1 && track->GetTrackStatus() == fStopAndKill) {
        G4ThreeVector stopPos = step->GetPostStepPoint()->GetPosition();
        man->FillH1(1, stopPos.z() / mm);
        fEventAction->SetStopPosition(stopPos);
    }
}