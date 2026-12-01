#include <G4MTRunManager.hh>
#include <G4RunManagerFactory.hh>
#include <G4VisManager.hh>
#include <G4VisExecutive.hh>
#include <ActionInitialization.hh>
#include <DetectorConstruction.hh>
#include <QBBC.hh>
#include <G4UImanager.hh>
#include <G4UIExecutive.hh>

int main(int argc, char** argv)
{
	G4UIExecutive* ui = nullptr;
	if (argc == 1) {
		ui = new G4UIExecutive(argc, argv);
	}

	// aвтоматически создаст многопоточный G4MTRunManager (если Geant4 собран с MT)
	auto* runManager = G4RunManagerFactory::CreateRunManager(G4RunManagerType::Default);

	runManager->SetUserInitialization(new DetectorConstruction());
	runManager->SetUserInitialization(new QBBC());
	runManager->SetUserInitialization(new ActionInitialization());

	G4UImanager* UImanager = G4UImanager::GetUIpointer();

	if (!ui) {
		G4String command = "/control/execute ";
		G4String fileName = argv[1];
		UImanager->ApplyCommand(command + fileName);
	}
	else {
		auto* visManager = new G4VisExecutive();
		visManager->Initialize();
		UImanager->ApplyCommand("/control/execute vis.mac");
		ui->SessionStart();
		delete visManager;
		delete ui;
	}

	delete runManager;
	return 0;
}