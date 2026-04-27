#include "ProxyElementImpl.H"
#include "XMLTokenizer.H"
#include "Node.H"
#include "TokenDirector.H"
#include "Element.H"
#include "VisitorInterface.H"

namespace dom
{
	ProxyElementImpl::ProxyElementImpl(XMLToken token, Node* outer) : pimplOuter(outer)
	{
		pendingTokens.push(token);
	}

	ProxyElementImpl::~ProxyElementImpl()
	{

	}
	void ProxyElementImpl::AddPendingToken(XMLToken token)
	{
		pendingTokens.push(token);
	}
	bool ProxyElementImpl::IsInitialized()
	{
		return initialized;
	}
	void ProxyElementImpl::Initialize()
	{
		initialized = true;
	}
	NodeList* ProxyElementImpl::getChildNodes()
	{
		if (!initialized)
		{
			TokenDirector::HydrateNode(pimplOuter);
		}
		return pimplOuter->getChildNodes();
	}
	const std::string& ProxyElementImpl::getTagName()
	{
		if (!initialized)
		{
			TokenDirector::HydrateNode(pimplOuter);
		}
		return pimplOuter->getNodeName();
	}
	std::queue<XMLToken>& ProxyElementImpl::GetPendingTokens()
	{
		return pendingTokens;
	}
	void ProxyElementImpl::ClearPendingTokens()
	{
		while (!pendingTokens.empty())
		{
			pendingTokens.pop();
		}
	}
	void ProxyElementImpl::Accept(VisitorInterface* visitor)
	{
		if (!initialized)
		{
			TokenDirector::HydrateNode(pimplOuter);
		}
		dynamic_cast<dom::Element*>(pimplOuter)->Accept(visitor);
	}
}