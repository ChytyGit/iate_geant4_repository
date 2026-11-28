#include <ActionInitialization.hh>

ActionInitialization::ActionInitialization() {}
ActionInitialization::~ActionInitialization() {}

void ActionInitialization::BuildForMaster() const
{
	SetUserAction(new RunAction);
}

void ActionInitialization::Build() const
{
	SetUserAction(new PrimaryGenerator());

	RunAction* runAction = new RunAction();
	SetUserAction(runAction);

	EventAction* eventAction = new EventAction(runAction);
	SetUserAction(eventAction);

	SetUserAction(new TrackingAction(eventAction));
	SetUserAction(new SteppingAction(eventAction));
}