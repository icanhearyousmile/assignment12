#include "ProxyElement.H"
#include "Document.H"
#include "ProxyElementImpl.H"
namespace dom 
{
	ProxyElement::ProxyElement(XMLToken token, Document* document) : Element("", document), Node("", dom::Node::NodeType::PROXY_ELEMENT, document)
	{
		impl = std::make_unique<ProxyElementImpl>(token, this);
	}

	ProxyElement::~ProxyElement()
	{
	}
	void ProxyElement::AddPendingToken(XMLToken token)
	{
		impl->AddPendingToken(token);
	}
	bool ProxyElement::IsInitialized()
	{
		return impl->IsInitialized();
	}
	void ProxyElement::Initialize()
	{
		impl->Initialize();
	}
	NodeList* ProxyElement::getChildNodes()
	{		
		if (!impl->IsInitialized())
		{
			return impl->getChildNodes();
		}
		return Node::getChildNodes();
	}
	const std::string& ProxyElement::getTagName()
	{
		return impl->getTagName();
	}	
	std::queue<XMLToken>& ProxyElement::GetPendingTokens()
	{
		return impl->GetPendingTokens();
	}
	void ProxyElement::ClearPendingTokens()
	{
		impl->ClearPendingTokens();
	}
	void ProxyElement::Accept(VisitorInterface* visitor)
	{
		if (!impl->IsInitialized())
		{
			impl->Accept(visitor);
		}
		else
		{
			Element::Accept(visitor);
		}
	}	
}