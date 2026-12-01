#include "RunAction.hh"

#include <G4AnalysisManager.hh>
#include <G4AccumulableManager.hh>
#include <G4Run.hh>
#include <G4SystemOfUnits.hh>

RunAction::RunAction()
    : fTotalEdep(0.)
{
    G4AccumulableManager::Instance()->RegisterAccumulable(fTotalEdep);

    auto* man = G4AnalysisManager::Instance();
    man->SetVerboseLevel(1);
    man->SetDefaultFileType("csv");

    man->CreateH1("Energy", "Energy deposit | depth (mm)", 250, 0., 250.);

    man->CreateH1("ProtonRange", "Proton stopping depth (mm)", 250, 0., 250.);

    man->CreateNtuple("Protons", "Primary proton summary");
    man->CreateNtupleIColumn("EventID");   // col 0
    man->CreateNtupleDColumn("Edep_MeV");  // col 1
    man->CreateNtupleDColumn("StopX_mm");  // col 2
    man->CreateNtupleDColumn("StopY_mm");  // col 3
    man->CreateNtupleDColumn("StopZ_mm");  // col 4
    man->FinishNtuple();
}

void RunAction::BeginOfRunAction(const G4Run*)
{
    // Сбрасываем значения перед каждым новым /run/beamOn
    G4AccumulableManager::Instance()->Reset();

    auto* man = G4AnalysisManager::Instance();
    man->OpenFile("hist"); // создаст файлы hist_(название гистограммы).cvs

    if (IsMaster()) {
        fTimer.Start();
    }
}

void RunAction::EndOfRunAction(const G4Run* run)
{
    // Сводим данные со всех рабочих потоков в главный поток
    G4AccumulableManager::Instance()->Merge();

    // Сохраняем объединённые гистограммы и закрываем файлы
    auto* man = G4AnalysisManager::Instance();
    man->Write();
    man->CloseFile();

    if (IsMaster()) {
        fTimer.Stop();
        G4int nEvents = run->GetNumberOfEvent();
        if (nEvents == 0) return;

        G4cout << "\n=== Run #" << run->GetRunID()
            << " (" << nEvents << " events) ===" << G4endl
            << "Mean Edep in water: "
            << (fTotalEdep.GetValue() / nEvents) / MeV << " MeV" << G4endl;
    }
}