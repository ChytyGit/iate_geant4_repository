#pragma once

#include <G4UserSteppingAction.hh>
#include <EventAction.hh>
#include <G4Step.hh>

class SteppingAction : public G4UserSteppingAction
{
public:
	SteppingAction(EventAction* eventAction);
	~SteppingAction();

	void UserSteppingAction(const G4Step* step) override;

private:
	EventAction* fEventAction;
};