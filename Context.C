#include "Context.H"
#include "StateInterface.H"
#include "StartingState.H"
#include "ProxyElement.H"
#include "Element.H"
#include "XMLTokenizer.H"
Context::Context()
{		
	TransitionTo(std::make_unique<StartingState>());
}
Context::~Context()
{

}
void Context::TransitionTo(std::unique_ptr<StateInterface> state)
{
	currentState = std::move(state);
	currentState->SetContext(this);
}

void Context::CloseElement()
{
	if (currentNodeHierarchy.size() == 0)
	{
		throw dom::DOMException(dom::DOMExceptionType::STATE_ERROR, "Closing Element when none exists.");
	}
	auto proxy = dynamic_cast<dom::ProxyElement*>(currentNodeHierarchy.top());
	if (proxy && !proxy->IsInitialized())
	{
		proxy->AddPendingToken(XMLToken("", XMLToken::TokenTypes::TAG_CLOSE_START));
	}
	currentNodeHierarchy.pop();
}