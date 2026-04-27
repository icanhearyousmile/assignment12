#include "StateInterface.H"
#include "Context.H"

StateInterface::StateInterface()
{
}
StateInterface::~StateInterface()
{
}

void StateInterface::SetContext(Context* newContext)
{
	this->context = newContext;
}