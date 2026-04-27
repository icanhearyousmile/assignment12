#include "DocumentImpl.H"
#include "Text.H"
#include "ProxyElement.H"
#include "Element.H"
#include "Attr.H"
namespace dom
{
	DocumentImpl::DocumentImpl(Document* outer) : pimplOuter(outer)
	{
	}

	DocumentImpl::~DocumentImpl()
	{
	}

	dom::Element* DocumentImpl::createProxyElement(XMLToken token)
	{
		return new ProxyElement(token, pimplOuter);
	}

	dom::Element* DocumentImpl::createElement(const std::string& tagName)
	{
		return new Element(tagName, pimplOuter);
	}

	dom::Text* DocumentImpl::createTextNode(const std::string& data)
	{
		return new Text(data, pimplOuter);
	}

	dom::Attr* DocumentImpl::createAttribute(const std::string& name)
	{
		return new Attr(name, pimplOuter);
	}

	dom::Element* DocumentImpl::getDocumentElement()
	{
		for (auto i = pimplOuter->getChildNodes()->begin(); i != pimplOuter->getChildNodes()->end(); i++)
			if ((*i)->getNodeType() == Node::NodeType::ELEMENT_NODE)
				return dynamic_cast<dom::Element*>(*i.operator->());

		return 0;
	}
}