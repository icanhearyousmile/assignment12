#include "ElementImpl.H"
#include "Attr.H"
#include "Element.H"
#include "Document.H"
namespace dom
{
	ElementImpl::ElementImpl(Document* document, Node* outer) : attributes(document), pimplOuter(outer)
	{
	}

	ElementImpl::~ElementImpl()
	{
	}

	const std::string& ElementImpl::getAttribute(const std::string& name)
	{
		for (NodeList::iterator i = attributes.begin(); i != attributes.end(); i++)
		{
			Attr* attr = dynamic_cast<Attr*>(*i.operator->());

			if (attr->getName().compare(name) == 0)
				return attr->getValue();
		}

		static const std::string empty_string("");
		return empty_string;
	}

	Attr* ElementImpl::getAttributeNode(const std::string& name)
	{
		for (NodeList::iterator i = attributes.begin(); i != attributes.end(); i++)
		{
			Attr* attr = dynamic_cast<Attr*>(*i.operator->());

			if (attr->getName().compare(name) == 0)
				return attr;
		}

		return 0;
	}

	NodeList* ElementImpl::getElementsByTagName(const std::string& tagName)
	{
		NodeList* nodeList = new NodeList();

		for (NodeList::iterator i = pimplOuter->getChildNodes()->begin(); i != pimplOuter->getChildNodes()->end(); i++)
		{
			Element* element;

			if ((element = dynamic_cast<Element*>(*i.operator->())) && element->getTagName().compare(tagName) == 0)
				nodeList->push_back(*i.operator->());
		}

		return nodeList;
	}

	const std::string& ElementImpl::getTagName()
	{
		return pimplOuter->getNodeName();
	}

	bool ElementImpl::hasAttribute(const std::string& name)
	{
		for (NodeList::iterator i = attributes.begin(); i != attributes.end(); i++)
		{
			Attr* attr = dynamic_cast<Attr*>(*i.operator->());

			if (attr->getName().compare(name) == 0)
				return true;
		}

		return false;
	}

	void ElementImpl::removeAttribute(const std::string& name)
	{
		for (NodeList::iterator i = attributes.begin(); i != attributes.end(); i++)
		{
			Attr* attr = dynamic_cast<Attr*>(*i.operator->());

			if (attr->getName().compare(name) == 0)
			{
				attributes.erase(i);
				return;
			}
		}
	}

	Attr* ElementImpl::removeAttributeNode(Attr* oldAttr)
	{
		for (NodeList::iterator i = attributes.begin(); i != attributes.end(); i++)
			if (*i.operator->() == oldAttr)
			{
				Attr* attribute = (Attr*)i.operator->();
				attributes.erase(i);
				return attribute;
			}

		throw DOMException(DOMExceptionType::NOT_FOUND_ERR, "Attribute not found.");
	}

	void ElementImpl::setAttribute(const std::string& name, const std::string& value)
	{
		for (NodeList::iterator i = attributes.begin(); i != attributes.end(); i++)
		{
			Attr* attr = dynamic_cast<Attr*>(*i.operator->());

			if (attr->getName().compare(name) == 0)
			{
				attr->setValue(value);
				return;
			}
		}

		Attr* attribute;
		attributes.push_back(attribute = new Attr(name, value, pimplOuter->getOwnerDocument()));
		attribute->setParent(pimplOuter);
	}

	Attr* ElementImpl::setAttributeNode(Attr* newAttr)
	{
		if (newAttr->getOwnerDocument() != pimplOuter->getOwnerDocument())
			throw DOMException(DOMExceptionType::WRONG_DOCUMENT_ERR, "Attribute not created by this document.");

		if (newAttr->getParentNode() != 0)
			throw DOMException(DOMExceptionType::INUSE_ATTRIBUTE_ERR, "Attribute in use by other element.");

		Attr* oldAttribute = 0;

		for (NodeList::iterator i = attributes.begin(); i != attributes.end(); i++)
			if (dynamic_cast<Attr*>(*i)->getName().compare(newAttr->getName()) == 0)
			{
				oldAttribute = (Attr*)i.operator->();
				attributes.erase(i);
				break;
			}

		newAttr->setParent(pimplOuter);
		attributes.push_back(newAttr);
		return oldAttribute;
	}
	NamedNodeMap* ElementImpl::getAttributes()
	{ 
		return &attributes; 
	}
	bool ElementImpl::hasAttributes()
	{ 
		return attributes.size() > 0; 
	}

}