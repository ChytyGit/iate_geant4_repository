#pragma once

#include <G4UserRunAction.hh>
#include <G4Accumulable.hh>
#include <G4Timer.hh>

class G4Run;

class RunAction : public G4UserRunAction
{
public:
    RunAction();
    ~RunAction() override = default;

    void BeginOfRunAction(const G4Run* run) override;
    void EndOfRunAction(const G4Run* run) override;

    void AddEdep(G4double edep) { fTotalEdep += edep; }

private:
    G4Accumulable<G4double> fTotalEdep;
    G4Timer fTimer;
};