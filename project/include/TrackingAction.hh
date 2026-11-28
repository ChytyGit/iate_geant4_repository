#pragma once

#include <G4UserTrackingAction.hh>
#include <G4Track.hh>
#include <EventAction.hh>
#include <G4OpticalPhoton.hh>
#include <G4VProcess.hh>

class TrackingAction : public G4UserTrackingAction
{
public:
	TrackingAction(EventAction* eventAction);
	~TrackingAction() override;

	void PreUserTrackingAction(const G4Track* track) override;
	void PostUserTrackingAction(const G4Track* track) override;
private:
	EventAction* fEventAction;
};