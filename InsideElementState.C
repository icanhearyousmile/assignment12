#include "InsideElementState.H"
#include "InsideAttrState.H"
#include "StartingState.H"
#include "Context.H"
#include "XMLTokenizer.H"
#include "Node.H"
#include "Document.H"
#include "ProxyElement.H"
#include "Element.H"
#include "Text.H"
#include "Attr.H"
InsideElementState::InsideElementState()
{
}
InsideElementState::~InsideElementState()
{
}
void InsideElementState::AddElement(XMLToken token)
{
	dom::Node* newNode;

	newNode = context->currentDocument->createProxyElement(token);
	context->currentNodeHierarchy.top()->appendChild(newNode);
	context->currentNodeHierarchy.push(newNode);
}
void InsideElementState::CloseElement()
{
	if (context->currentNodeHierarchy.empty())
	{
		context->TransitionTo(std::make_unique<StartingState>());
	}	
}
void InsideElementState::AddAttribute(XMLToken token)
{
	if (context->currentNodeHierarchy.empty())
	{
		throw dom::DOMException(dom::DOMExceptionType::STATE_ERROR, "Add Attribute Value invalid in InsideElementState when there is no element.");
	}
	auto currentTop = context->currentNodeHierarchy.top();
	auto proxy = dynamic_cast<dom::ProxyElement*>(currentTop);
	if (proxy && proxy->IsInitialized())
	{
		auto element = dynamic_cast<dom::Element*>(proxy);
		if (element)
		{
			auto newAttribute = context->currentDocument->createAttribute(token.getToken());
			element->setAttributeNode(newAttribute);
			context->currentNodeHierarchy.push(newAttribute);
		}
	}
	else
	{
		proxy->AddPendingToken(token);
	}
	context->TransitionTo(std::make_unique<InsideAttrState>());
}
void InsideElementState::SetAttributeValue(XMLToken token)
{
	throw dom::DOMException(dom::DOMExceptionType::STATE_ERROR, "Setting Attribute Value invalid in InsideElementState.");
}
void InsideElementState::AddText(XMLToken token)
{
	if (context->currentNodeHierarchy.empty())
	{
		throw dom::DOMException(dom::DOMExceptionType::STATE_ERROR, "Add Text Value invalid in InsideElementState when there is no element.");
	}
	auto currentTop = context->currentNodeHierarchy.top();
	auto proxy = dynamic_cast<dom::ProxyElement*>(currentTop);
	if (proxy && !proxy->IsInitialized())
	{
		proxy->AddPendingToken(token);
	}
	else
	{
		auto newText = context->currentDocument->createTextNode(token.getToken());
		currentTop->appendChild(newText);
	}
	
}