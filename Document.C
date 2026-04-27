#include "Document.H"
#include "DocumentImpl.H"
#include "VisitorInterface.H"
#include <memory>
namespace dom
{
	Document::Document() : Node("", Node::NodeType::DOCUMENT_NODE, this)
	{
		impl = std::make_unique<DocumentImpl>(this);
	}

	Document::~Document()
	{
	}

	Element* Document::createProxyElement(XMLToken token)
	{
		return impl->createProxyElement(token);
	}

	Element* Document::createElement(const std::string& tagName)
	{
		return impl->createElement(tagName);
	}

	Text* Document::createTextNode(const std::string& data)
	{
		return impl->createTextNode(data);
	}

	Attr* Document::createAttribute(const std::string& name)
	{
		return impl->createAttribute(name);
	}

	Element* Document::getDocumentElement()
	{
		return impl->getDocumentElement();
	}
	void Document::Accept(VisitorInterface* visitor)
	{
		visitor->VisitDocument(this);
	}
}