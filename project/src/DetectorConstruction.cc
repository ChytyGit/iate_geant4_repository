#include <DetectorConstruction.hh> // здесь мы подключаем наш интерфейс

DetectorConstruction::DetectorConstruction() {}
DetectorConstruction::~DetectorConstruction() {}

G4VPhysicalVolume*  DetectorConstruction::Construct()
{
	G4NistManager* nistManager = G4NistManager::Instance(); // про материпы позже
	G4Material* worldMat = nistManager->FindOrBuildMaterial("G4_AIR");
	G4Material* scintMat = nistManager->FindOrBuildMaterial("G4_PLASTIC_SC_VINYLTOLUENE");
	G4Material* leadMat = nistManager->FindOrBuildMaterial("G4_Pb");

	G4double worldLength = 1. * m; // для каждой геометрии лучше отдельно указывать все размеры
									// такой способ позволяет держать структуру и быстро изменять в случае надобности
	G4double worldWidth = worldLength;
	G4double worldHigh = worldLength;

	G4Box* worldSolid = new G4Box("worldSolid", worldLength, worldWidth, worldHigh); // Создаём SolidVolume. Названия должны согласоваться с объектом, т. е.
																					 // для мирового объёма всё начинаем на world и добавляем тип объёма
	G4LogicalVolume* worldLogical = new G4LogicalVolume(worldSolid, worldMat, "worldLogical"); //Создаём LogicalVolume
	G4VPhysicalVolume* worldPhysical = new G4PVPlacement(0, G4ThreeVector(0., 0., 0.), "worldPhysical", worldLogical, 0, false, 0); // Создаём PhysicalVolume

	G4VisAttributes* worldAtt = new G4VisAttributes();
	worldAtt->SetVisibility(false); // Делаем мировой куб невидимым; если нужна видимость, то меняем на true
	worldLogical->SetVisAttributes(worldAtt);

	G4Box* leadSolid = new G4Box("leadSolid", 10. * cm, 20. * cm, 1. * cm);
	G4LogicalVolume* leadLogical = new G4LogicalVolume(leadSolid, leadMat, "leadLogical");
	new G4PVPlacement(0, G4ThreeVector(0., 0., 35. * cm), "leadPhysical", leadLogical, worldPhysical, false, 0);

	G4VisAttributes* leadAtt = new G4VisAttributes(true, G4Colour(0.5, 0.5, 0.6, 0.7));
	leadLogical->SetVisAttributes(leadAtt);

	G4double scintLength = 10 * cm;
	G4double scintWidth = 5 * cm;
	G4double scintHigh = 20 * cm;

	G4double scX = 0 * cm;
	G4double scY = 0 * cm;
	G4double scZ = 50 * cm;

	G4Box* scintSolid = new G4Box("scintSolid", scintLength, scintHigh, scintWidth);
	scintLogical = new G4LogicalVolume(scintSolid, scintMat, "scintLogical");
	G4VPhysicalVolume* scintPhysical = new G4PVPlacement(0, G4ThreeVector(scX, scY, scZ), "scintPhysical", scintLogical, worldPhysical, false, 0);

	G4VisAttributes* scintAtt = new G4VisAttributes(true, G4Colour(255, 0 , 0, 0.8));
	scintLogical->SetVisAttributes(scintAtt);

	G4MaterialPropertiesTable* MPTscint = new G4MaterialPropertiesTable();
	std::vector<G4double> photonEnergy = { 2.0 * eV, 2.5 * eV, 2.8 * eV, 3.2 * eV };
	std::vector<G4double> refractiveIndex = { 1.58, 1.58, 1.58, 1.58 };
	std::vector<G4double> spectrum = { 0.1, 0.5, 1.0, 0.2 }; //эффективонсть
	MPTscint->AddProperty("RINDEX", photonEnergy, refractiveIndex);
	MPTscint->AddProperty("SCINTILLATIONCOMPONENT1", photonEnergy, spectrum); //связь эффективности и энергии
	MPTscint->AddConstProperty("SCINTILLATIONYIELD", 100. / MeV); //общий световыход
	MPTscint->AddConstProperty("RESOLUTIONSCALE", 1.0);
	MPTscint->AddConstProperty("SCINTILLATIONTIMECONSTANT1", 2.4 * ns); //время высвечивания
	MPTscint->AddConstProperty("SCINTILLATIONYIELD1", 1.0); //быстрая компонента свечения
	scintMat->SetMaterialPropertiesTable(MPTscint);

	// =======Объединение объёмов=======
	//G4Box* box = new G4Box("Box", 4 * cm, 4 * cm, 4 * cm);
	//G4LogicalVolume* boxLogical = new G4LogicalVolume(box, worldMat, "boxLogical");
	//G4Tubs* cylinder = new G4Tubs("Cylinder", 0. * cm, 5. * cm, 5. * cm, 0., 2 * CLHEP::pi);
	//G4UnionSolid* unionSolid = new G4UnionSolid("unionSolid", box, cylinder, 0, G4ThreeVector(0., 0., 2. * cm)); // здесь "box" - главный объём, cylinder - вторичный.
	//																											  // это значит, что cylinder ставится в координатах относительно box	
	//G4LogicalVolume* unionLogical = new G4LogicalVolume(unionSolid, worldMat, "unionLogical");
	//G4VPhysicalVolume* unionPhysical = new G4PVPlacement(0, G4ThreeVector(0., 0., 0.), unionLogical, "unionPhysical", worldLogical, false, 0, false);
	// =================================
	
	// ========Вычитание объёмов========
	//G4Box* box = new G4Box("Box", 4 * cm, 4 * cm, 4 * cm);
	//G4LogicalVolume* boxLogical = new G4LogicalVolume(box, worldMat, "boxLogical");
	//G4Tubs* cylinder = new G4Tubs("Cylinder", 0. * cm, 5. * cm, 5. * cm, 0., 2 * CLHEP::pi);
	//G4SubtractionSolid* substractionSolid = new G4SubtractionSolid("unionSolid", box, cylinder, 0, G4ThreeVector(0., 0., 2. * cm)); // как и в случае сложение box - главыный, cylinder - вторичный
	//																																// соответственно, вычитаем из box
	//G4LogicalVolume* substractionLogical = new G4LogicalVolume(substractionSolid, worldMat, "unionLogical");
	//G4VPhysicalVolume* substractionPhysical = new G4PVPlacement(0, G4ThreeVector(0., 0., 0.), substractionLogical, "unionPhysical", worldLogical, false, 0, false);
	// =================================

	// =======Пересечение объёмов=======
	//G4Box* box = new G4Box("Box", 4 * cm, 4 * cm, 4 * cm);
	//G4LogicalVolume* boxLogical = new G4LogicalVolume(box, worldMat, "boxLogical");
	//G4Tubs* cylinder = new G4Tubs("Cylinder", 0. * cm, 5. * cm, 5. * cm, 0., 2 * CLHEP::pi);
	//G4IntersectionSolid* intersectionSolid = new G4IntersectionSolid("unionSolid", box, cylinder, 0, G4ThreeVector(0., 0., 2. * cm)); // объединяем два объёма
	//G4LogicalVolume* intersectionLogical = new G4LogicalVolume(intersectionSolid, worldMat, "unionLogical");
	//G4VPhysicalVolume* intersectionPhysical = new G4PVPlacement(0, G4ThreeVector(0., 0., 0.), intersectionLogical, "unionPhysical", worldLogical, false, 0, false);
	// =================================

	// =======Копирование объёмов=======
	//G4Box* box = new G4Box("Box", 4 * cm, 4 * cm, 4 * cm);
	//G4LogicalVolume* boxLogical = new G4LogicalVolume(box, worldMat, "boxLogical");
	//for (int i = 0; i < 4; i++)
	//{
	//	G4VPhysicalVolume* boxPhysical = new G4PVPlacement(0, G4ThreeVector(0, 0, i * 10 * cm), boxLogical, "boxPhysical", worldLogical, true, i);
	//}
	// =================================

	return worldPhysical;
}

void DetectorConstruction::ConstructSDandField()
{
	//auto scintSD = new SensitiveDetector("scintDetector"); // реализация чувствительного детектора
	//G4SDManager::GetSDMpointer()->AddNewDetector(scintSD);
	//SetSensitiveDetector(scintLogical, scintSD);
}