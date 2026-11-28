#pragma once
#include <G4VUserActionInitialization.hh>
#include <RunAction.hh>
#include <PrimaryGenerator.hh>
#include <EventAction.hh>
#include <TrackingAction.hh>
#include <SteppingAction.hh>

class ActionInitialization : public G4VUserActionInitialization
{
public:
	ActionInitialization();
	~ActionInitialization();

	void Build() const override;
	void BuildForMaster() const override;
};