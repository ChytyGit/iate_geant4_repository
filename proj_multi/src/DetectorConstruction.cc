#include "DetectorConstruction.hh"

#include <G4NistManager.hh>
#include <G4Box.hh>
#include <G4LogicalVolume.hh>
#include <G4PVPlacement.hh>
#include <G4VisAttributes.hh>
#include <G4SystemOfUnits.hh>

G4VPhysicalVolume* DetectorConstruction::Construct()
{
	G4NistManager* nist = G4NistManager::Instance();
	G4Material* worldMat = nist->FindOrBuildMaterial("G4_AIR");
	G4Material* waterMat = nist->FindOrBuildMaterial("G4_WATER");

	auto* worldSolid = new G4Box("worldSolid", 0.5 * m, 0.5 * m, 0.5 * m);
	auto* worldLogical = new G4LogicalVolume(worldSolid, worldMat, "worldLogical");
	auto* worldPhysical = new G4PVPlacement(
		nullptr, G4ThreeVector(), worldLogical, "worldPhysical", nullptr, false, 0, true);

	worldLogical->SetVisAttributes(G4VisAttributes::GetInvisible());

	auto* waterSolid = new G4Box("waterSolid", 10. * cm, 10. * cm, 12.5 * cm);
	auto* waterLogical = new G4LogicalVolume(waterSolid, waterMat, "waterLogical");
	new G4PVPlacement(
		nullptr, G4ThreeVector(0., 0., 12.5 * cm), waterLogical, "waterPhysical",
		worldLogical, false, 0, true);

	auto* waterVis = new G4VisAttributes(G4Colour(0.0, 0.5, 1.0, 0.4));
	waterVis->SetForceSolid(true);
	waterLogical->SetVisAttributes(waterVis);

	return worldPhysical;
}