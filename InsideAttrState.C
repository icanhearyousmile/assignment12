#include "InsideAttrState.H"
#include "InsideElementState.H"
#include "Context.H"
#include "XMLTokenizer.H"
#include "Node.H"
#include "ProxyElement.H"
#include "Element.H"

InsideAttrState::InsideAttrState()
{
}
InsideAttrState::~InsideAttrState()
{
}
void InsideAttrState::AddElement(XMLToken token)
{
	throw dom::DOMException(dom::DOMExceptionType::STATE_ERROR, "Cannot add element before setting the attribute value!");
}
void InsideAttrState::CloseElement()
{
	throw dom::DOMException(dom::DOMExceptionType::STATE_ERROR, "Cannot close element before setting the attribute value!");
}
void InsideAttrState::AddAttribute(XMLToken token)
{
	throw dom::DOMException(dom::DOMExceptionType::STATE_ERROR, "Cannot add more attributes before setting the attribute value!");
}
void InsideAttrState::SetAttributeValue(XMLToken token)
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
		context->currentNodeHierarchy.top()->setNodeValue(token.getToken());
		context->currentNodeHierarchy.pop();
	}
	context->TransitionTo(std::make_unique<InsideElementState>());
}
void InsideAttrState::AddText(XMLToken token)
{
	throw dom::DOMException(dom::DOMExceptionType::STATE_ERROR, "Cannot add text before setting the attribute value!");
}