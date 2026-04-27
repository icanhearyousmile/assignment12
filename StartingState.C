#include "StartingState.H"
#include "InsideElementState.H"
#include "XMLTokenizer.H"
#include "Node.H"
#include "Context.H"
#include "Document.H"
#include "Element.H"
#include "ProxyElement.H"
#include "Attr.H"
#include "Text.H"

StartingState::StartingState()
{
}
StartingState::~StartingState()
{
}
void StartingState::AddElement(XMLToken token)
{
	dom::Node* newNode;
	if (context->currentNodeHierarchy.empty())
	{
		newNode = context->currentDocument->createElement(token.getToken());
		context->currentDocument->appendChild(newNode);
	}	
	context->currentNodeHierarchy.push(newNode);
	context->TransitionTo(std::make_unique<InsideElementState>());
}
void StartingState::CloseElement()
{
	throw dom::DOMException(dom::DOMExceptionType::STATE_ERROR, "Close Element invalid in starting state.");
}
void StartingState::AddAttribute(XMLToken token)
{
	throw dom::DOMException(dom::DOMExceptionType::STATE_ERROR, "Adding Attributes invalid in starting state.");
}
void StartingState::SetAttributeValue(XMLToken token)
{
	throw dom::DOMException(dom::DOMExceptionType::STATE_ERROR, "Setting Attribute Value invalid in starting state.");
}
void StartingState::AddText(XMLToken token)
{
	throw dom::DOMException(dom::DOMExceptionType::STATE_ERROR, "Adding Text invalid in starting state.");
}