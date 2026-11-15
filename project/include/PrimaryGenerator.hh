#pragma once

#include <G4VUserPrimaryGeneratorAction.hh>
#include <G4ParticleGun.hh>
#include <G4Electron.hh> // частица-электрон
#include <G4RandomTools.hh>
#include <G4MuonMinus.hh>
#include <G4UnitsTable.hh>
#include <G4SystemOfUnits.hh>
#include <G4ParticleTable.hh>


class PrimaryGenerator : public G4VUserPrimaryGeneratorAction
{
public:
	PrimaryGenerator();
	~PrimaryGenerator();

	void GeneratePrimaries(G4Event*) override; // главный метод, в котором должна быть определена логика генерации частиц. Его вызывает runManager
private:
	G4ParticleGun* particleGun;
};