#pragma once

#include <G4UserEventAction.hh>
#include <globals.hh>
#include <G4Event.hh>
#include <G4SystemOfUnits.hh>
#include <G4AnalysisManager.hh>
#include <G4ThreeVector.hh>

class RunAction;
class G4Event;

class EventAction : public G4UserEventAction
{
public:
    explicit EventAction(RunAction* runAction);
    ~EventAction() override = default;

    void BeginOfEventAction(const G4Event* event) override;
    void EndOfEventAction(const G4Event* event) override;

    void AddEdep(G4double edep) { fEdepWater += edep; }
    void SetStopPosition(const G4ThreeVector& pos) { fStopPos = pos; }

private:
    RunAction* fRunAction = nullptr;
    G4double fEdepWater = 0.;
    G4ThreeVector fStopPos{ 0., 0., -1. };
};