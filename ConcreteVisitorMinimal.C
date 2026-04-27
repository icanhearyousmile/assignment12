#include "ConcreteVisitorMinimal.H"
#include "Attr.H"
#include "Element.H"
#include "Document.H"
#include "Text.H"
#include <ios>
namespace dom
{
	ConcreteVisitorMinimal::ConcreteVisitorMinimal(const std::string& filename) : indentationLevel(0), file(filename.c_str(), std::ios_base::out)
	{
	}
	ConcreteVisitorMinimal::~ConcreteVisitorMinimal()
	{
	}
	void ConcreteVisitorMinimal::VisitAttribute(dom::Attr* element)
	{
		file << " " << element->getName() << "=\"" << element->getValue() << "\"";
	}
	void ConcreteVisitorMinimal::VisitDocument(dom::Document* element)
	{
		file << "<? xml version=\"1.0\" encoding=\"UTF-8\"?>";
		element->getDocumentElement()->Accept(this);
	}
	void ConcreteVisitorMinimal::VisitElement(dom::Element* element)
	{
		file << "<" << element->getTagName();

		int	attrCount = 0;

		for (dom::NamedNodeMap::iterator i = element->getAttributes()->begin();
			i != element->getAttributes()->end();
			i++)
		{
			dynamic_cast<dom::Attr*>(*i)->Accept(this);
			attrCount++;
		}

		if (element->getChildNodes()->size() == 0)
		{
			file << "/>";
		}
		else
		{
			file << ">";
			indentationLevel++;

			for (dom::NodeList::iterator i = element->getChildNodes()->begin();
				i != element->getChildNodes()->end();
				i++)
				if (dynamic_cast<dom::Element*>(*i) != 0)
				{
					dynamic_cast<dom::Element*>(*i)->Accept(this);
				}
				else if (dynamic_cast<dom::Text*>(*i) != 0)
				{
					dynamic_cast<dom::Text*>(*i)->Accept(this);
				}

			indentationLevel--;

			file << "</" << element->getTagName() + ">";
		}
	}
	void ConcreteVisitorMinimal::VisitText(dom::Text* element)
	{
		file << element->getData();
	}
}